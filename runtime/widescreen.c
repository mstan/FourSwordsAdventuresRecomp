/* SPDX-License-Identifier: MIT */
#include "backend/native_function_abi.h"
#include "gcnllr/native_ui_view.h"
#include <math.h>
#include <string.h>

/* The original NTSC scanout is 608 by 448. The shared display policy
 * returns 1 for the original view and latches new dimensions per field. */
static float expansion(void) {
    const float ratio = dr_native_ui_view_pixel_aspect(608,448);
    return isfinite(ratio) && ratio > 0.f ? ratio : 1.f;
}

static float coord(const u8* at) {
    const u32 bits = dr_native_read_be(at,4);
    float n;
    memcpy(&n,&bits,sizeof(n));
    return n;
}

/* Preserve the follow target and gameplay bounds. Slide the projection
 * toward the inside of the room when a centered extension would expose
 * the map edge. Light and world transforms must use the same offset. */
void fsa_camera(DrNativeCpu* cpu) {
    unsigned matrix, view;
    switch (cpu->lr) {
    case 0x8030cc1c: matrix=0x34;  view=0x04; break;
    case 0x8030cc50: matrix=0x114; view=0x04; break;
    case 0x8030deb8: matrix=0xa4;  view=0x74; break;
    case 0x8030def4: matrix=0x114; view=0x74; break;
    default: return;
    }
    const float ratio = expansion();
    if (ratio == 1.f) return;
    const double left = cpu->fpr[3].lane[0];
    const double right = cpu->fpr[4].lane[0];
    if (!isfinite(left) || !isfinite(right) || right <= left) return;
    const double extra = (right-left)*0.5*(ratio-1.f);
    double shift = 0;
    const u8* p = dr_native_mem1(cpu,cpu->gpr[3]-matrix,0x174);
    if (p && extra > 0) {
        const double x = -coord(p+view+12);
        const double min = coord(p+0x154), max = coord(p+0x15c);
        if (isfinite(x) && isfinite(min) && isfinite(max) && max > min &&
            x + left >= min-1 && x + right <= max+1) {
            const double lo = min - (x + left - extra);
            const double hi = max - (x + right + extra);
            shift = lo <= hi ? fmax(lo, fmin(0,hi)) : (lo+hi)*0.5;
        }
    }
    cpu->fpr[3].lane[0] = (float)(left-extra+shift);
    cpu->fpr[4].lane[0] = (float)(right+extra+shift);
}

/* J2D stores short ASCII pane identifiers right-aligned in the eight-byte
 * tag. Only player elements move with a corner. Banners and story frames
 * are multi-part artwork and must move as a single centered composition. */
static float player_anchor(DrNativeCpu* cpu, const u8* bytes) {
    char name[9]={0};
    unsigned first=0;
    while (first<8 && !bytes[first]) ++first;
    memcpy(name,bytes+first,8-first);
    if (name[0]!='P') return 0.f;
    const char* id=NULL;
    if (name[1]=='p' && (name[3]=='i' || (name[3]=='r' && name[4]=='a'))) id=name+2;
    else if (name[2]=='s' || name[2]=='r') id=name+1;
    if (!id || *id<'1' || *id>'4') return 0.f;
    /* Indoors the game draws a separate live avatar at the original
     * pane pivot. Keep the complete corner group relative to that pivot
     * so its ring, item and counter stay together on wider displays. */
    const u8* global = dr_native_mem1(cpu,0x8053ac90,4);
    const u32 manager = global ? dr_native_read_be(global,4) : 0;
    const u8* slots = manager ? dr_native_mem1(cpu,manager,20) : NULL;
    const u32 actor = slots ? dr_native_read_be(slots+4*(*id-'0'),4) : 0;
    const u8* player = actor ? dr_native_mem1(cpu,actor,0x3b8) : NULL;
    if (player && dr_native_read_be(player+4,4)==(u32)(*id-'1') &&
        dr_native_read_be(player+0x3b4,4)>=8) {
        const float pivot = *id=='1' || *id=='3' ? 65.f : 543.f;
        return 2.f*pivot/640.f-1.f;
    }
    /* The hardware clips the final 32 columns of the 640-wide EFB. */
    return *id=='1' || *id=='3' ? -1.f : 2.f*608.f/640.f-1.f;
}

u32 fsa_view_begin(DrNativeCpu* cpu,u32 leaf) {
    const float ratio = expansion();
    if (ratio == 1.f) return UINT32_MAX;
    float anchor = 608.f/640.f-1.f;
    if (leaf) {
        const u8* p = dr_native_mem1(cpu,cpu->gpr[3],0x40);
        if (p) {
            const float player=player_anchor(cpu,p+0x10);
            if (player) anchor=player;
            if (coord(p+0x30)<=0.f && coord(p+0x34)<=0.f &&
                coord(p+0x38)>=608.f && coord(p+0x3c)>=448.f)
                return dr_native_ui_view_begin(cpu,1.f,0.f);
        }
    }
    return dr_native_ui_view_begin(cpu,ratio,anchor);
}

/* The tile dictionary packs four 8x8 corners per entry. High bits
 * select a palette. Only the two mirrored tree-base entries have
 * empty foreground padding here. A replaced tile remains drawable. */
int fsa_empty_tree_corner(DrNativeCpu* cpu,u32 map,u32 offset) {
    const u8* state=dr_native_mem1(cpu,map,0x28);
    if (!state) return 0;
    const u32 base=dr_native_read_be(state+0x24,4);
    const u32 group=offset & ~7u;
    if (!base || base>UINT32_MAX-group) return 0;
    const u8* entry=dr_native_mem1(cpu,base+group,8);
    if (!entry) return 0;
    const u32 upper=dr_native_read_be(entry,4)&0x0fff0fffu;
    if ((upper!=0x05770400u && upper!=0x05790578u) ||
        (dr_native_read_be(entry+4,4)&0x0fff0fffu)!=0x04000400u) return 0;
    const u32 atlas=dr_native_read_be(state+4,4);
    const u8* pixels=atlas ? dr_native_mem1(cpu,atlas,32) : NULL;
    static const u8 empty[32]={0};
    return pixels && memcmp(pixels,empty,sizeof empty)==0;
}

/* The packet builder checks the active room and object flags first, then
 * drops centers outside [-64,320). Pass the original marker template to
 * the display only. The six pieces come from the linked client's current
 * sprite bank, including any in-memory replacements. */
void fsa_handheld_marker(DrNativeCpu* cpu,u32 port,u32 address) {
    const u8* entry=dr_native_mem1(cpu,address,0x28);
    if (!entry || dr_native_read_be(entry+8,4)!=12 || entry[0x20]!=2) return;
    const u32 frame=dr_native_read_be(entry+0x1c,4);
    if (frame<16 || frame>19) return;
    const float x=coord(entry+16),y=coord(entry+20)-coord(entry+24);
    if (x>=0 && x<512 && y>=0 && y<512)
        dr_native_handheld_object(cpu,port,(int)x,(int)y,0x21000,frame,6,3);
}
