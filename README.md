# The Legend of Zelda: Four Swords Adventures

Native GameCube project for the USA disc (G4SE01, revision 0).
Four-player support is in development. There is no playable release yet.

## Developer build

The current submodule pin builds the GameCube baseline only. For linked
development, initialize the engine checkout recursively and use a GCNLLR
checkout with handheld support. Set `GCNLLR_CORE_SOURCE_DIR` to a gc-wii-core
checkout with command-driven serial devices and `GCNLLR_GBA_ROOT` to a
GBArecomp checkout with embedded multiboot support. Initialize their
submodules as well. Run the shared title build from this repository root.

```text
python <engine>/tools/title.py --title title.json build --quality release --disc <original.iso> --bios <firmware-directory> --work-root <external-build-directory>
```

The game sends its handheld program over the four serial ports. Each
controller slot maps to the same numbered handheld. Use the D-pad or left
stick for movement, A, B, L, R and Start as labeled, and X or Z for Select.
In a handheld window, Ctrl+Home restores the default row of four windows.
The launcher profile keeps the last handheld layout between sessions.

The title profile pins [FSA decompilation annotations](https://github.com/999sian/fsa-decomp)
for the matching USA executable. The Game Boy Advance client belongs to the
original disc. Keep all generated sources, game data and firmware outside this
repository.
