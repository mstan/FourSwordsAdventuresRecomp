# The Legend of Zelda: Four Swords Adventures

Native GameCube project for the USA disc (G4SE01, revision 0).
Four-player support is in development. There is no playable release yet.

## Developer build

Initialize submodules recursively. Use the shared engine's title build from
the repository root with the unmodified disc and developer firmware directory.

```text
python gcnllr/tools/title.py --title title.json build --quality release --disc <original.iso> --bios <firmware-directory> --work-root <external-build-directory>
```

The title profile pins [FSA decompilation annotations](https://github.com/999sian/fsa-decomp)
for the matching USA executable. The Game Boy Advance client belongs to the
original disc. Keep all generated sources, game data and firmware outside this
repository.
