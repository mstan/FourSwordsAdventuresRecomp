# SPDX-License-Identifier: MIT
"""G4SE01 drawing boundaries for the shared native view transforms."""
from native_hook_codegen import wrap_bodies


def after_dol(output, profile, options):
    def scope(layer):
        return ('    extern u32 fsa_view_begin(DrNativeCpu*,u32);\n'
                '    extern void dr_native_ui_view_end(DrNativeCpu*,u32);\n'
                f'    const u32 fsa_token=fsa_view_begin(cpu,{layer}u);',
                'dr_native_ui_view_end(cpu,fsa_token);')

    camera = ('    extern void fsa_camera(DrNativeCpu*);\n'
              '    if (!cpu->continue_pc) fsa_camera(cpu);', '')
    hooks = {
        '0x80046FB4': camera,  # Ortho
        '0x80046DFC': camera,  # LightOrtho
        '0x8009D340': scope(0),  # J2DScreen::draw
    }
    # Picture, text and window leaves see the pane's final global bounds.
    for address in ('0x80098E80', '0x8009F1B8', '0x800A0DF8',
                    '0x800A2470', '0x800B1E84', '0x800B6518'):
        hooks[address] = scope(1)
    wrap_bodies(output, hooks)
    _empty_tree_corners(output)
    _handheld_markers(output)


def _handheld_markers(output):
    """Mirror the sender's approved scene before horizontal packet clipping."""
    # r22 is reused for the projected x after the first object. The
    # base of the port's 16-entry list survives even a yielded call.
    port = '(r[31]-0x80504A38u)/0x280u'
    edits = {
        'loc_8030672C': 'dr_native_handheld_begin(cpu,r[22])',
        'loc_803067B8': f'fsa_handheld_marker(cpu,{port},r[25])',
        'loc_803068BC': f'dr_native_handheld_end(cpu,{port})',
    }
    for path in output.glob('native_[0-9]*.c'):
        source = path.read_text(encoding='utf-8')
        if 'static void dr_native_body_803066F0(' not in source:
            continue
        for label, call in edits.items():
            mark = label + ': ;'
            if source.count(mark) != 1:
                raise ValueError('Missing handheld scene boundary ' + label)
            args = 'DrNativeCpu*,u32,u32' if 'r[25]' in call else 'DrNativeCpu*,u32'
            name = call.split('(')[0]
            source = source.replace(mark, mark + f'\n    {{ extern void {name}({args}); {call}; }}')
        path.write_text(source, encoding='utf-8', newline='\n')
        return
    raise ValueError('Missing handheld scene sender')


def _empty_tree_corners(output):
    """Keep the foreground grid's submitted count but collapse empty corners.

    The mirrored canopy has a zero tile with only the horizontal flip bit
    set. Its quad still covers actors in front of the trunk. Leave the
    ground pass, foliage and custom tile graphics alone.
    """
    begin = 'static void dr_native_body_802FC268(DrNativeCpu* cpu, u8* mem) {'
    advance = '    r[15] = r[15] + 0x00000001u;'
    retreat = '    r[3] = r[3] + 0xFFFFFFFFu;'
    for path in output.glob('native_[0-9]*.c'):
        source = path.read_text(encoding='utf-8')
        if begin not in source:
            continue
        start = source.index(begin)
        end = source.index('\n}', start)
        body = source[start:end]
        if body.count(advance) != 1 or body.count(retreat) != 1 or 'r[3] = r[24] + r[9];' not in body:
            raise ValueError('Unexpected foreground tile emitter')
        # r15 is the right column. Both right corners use its increment.
        code = (advance + '\n'
                '    extern int fsa_empty_tree_corner(DrNativeCpu*,u32,u32);\n'
                '    if (r[26] == 0x400u && fsa_empty_tree_corner(cpu,r[29],r[10])) --r[15];')
        # The bottom-left corner normally steps back from the right.
        # If the two columns coincide there is no step back either.
        bottom = retreat + '\n    if (r[15] == r[24] + r[9]) ++r[3];'
        patched = body.replace(advance, code).replace(retreat, bottom)
        path.write_text(source[:start] + patched + source[end:],
                        encoding='utf-8', newline='\n')
        return
    raise ValueError('Missing foreground tile emitter')
