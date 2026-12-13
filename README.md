# The Legend of Zelda: Four Swords Adventures

Native GameCube project for the USA disc (G4SE01, revision 0).
Four-player support is in development. There is no playable release yet.

## Developer build

From the repository root, initialize GCNLLR and build with the original USA
disc image. GCNLLR fetches its pinned GBArecomp revision automatically for
titles that declare a handheld client. No separate GBA ROM is required.

```text
git submodule update --init --recursive
python gcnllr/tools/title.py --title title.json build --quality release --disc <original.iso> --bios <firmware-directory> --work-root <external-build-directory>
```

A local development build reached gameplay with four independently controlled
characters. A disconnect on the way to the map is still under investigation.

The game sends its handheld program over the four serial ports. Each
controller slot maps to the same numbered handheld. Use the D-pad or left
stick for movement, A, B, L, R and Start as labeled, and X or Z for Select.
In a handheld window, Ctrl+Home restores the default row of four windows.
The launcher profile keeps the last handheld layout between sessions.

The title profile pins [FSA decompilation annotations](https://github.com/999sian/fsa-decomp)
for the matching USA executable. The Game Boy Advance client belongs to the
original disc. Keep all generated sources, game data and firmware outside this
repository.

## Local review

For an offline development build, use the contents of `qa/lake-hylia.json`
as the optional `setup` object in the GCNLLR review manifest. Set `build` to
the native executable SHA-256. Select Four Player Game, pause in the review
panel during the opening story text, choose **Skip to Lake Hylia**, then
resume. The shortcut requests the first stage in memory and bypasses the
map. Play through the opening normally when checking the map connection.
