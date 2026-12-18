# The Legend of Zelda: Four Swords Adventures

> [!WARNING]
> **Early preview — playtesters wanted**
>
> This game boots and appears to run well, but hasn’t been tested from start to finish.
>
> We’re sharing the source to show what [gcnllr](https://github.com/mstan/gcnllr) can do and find early playtesters. Build from source or [join RAID](https://discord.gg/Ad9BwSzctP) to request a playtest build.

![The Legend of Zelda: Four Swords Adventures gameplay](docs/preview/01-four-players-at-lake-hylia.jpg)

<a href="docs/preview/02-the-castle-bridge.jpg"><img src="docs/preview/02-the-castle-bridge.jpg" width="49%" alt="The Legend of Zelda: Four Swords Adventures — the castle bridge"></a> <a href="docs/preview/03-the-four-links.jpg"><img src="docs/preview/03-the-four-links.jpg" width="49%" alt="The Legend of Zelda: Four Swords Adventures — the four links"></a>

Native GameCube project for the USA disc (G4SE01, revision 0).
The Windows x64 playtest includes the compiled GameCube and handheld runtimes.
Extract the complete ZIP, open FourSwordsAdventures.exe, and select your
USA disc image in the launcher. Builds from this revision start without
`ipl.bin`. Older packages may still ask for a matching GameCube IPL.

## Developer build

From the repository root, initialize GCNLLR and build with the original USA
disc image. GCNLLR fetches its pinned GBArecomp revision automatically for
titles that declare a handheld client. No separate GBA ROM is required.

Install stable Rust and Cargo on the developer machine for the engine's pinned
compression library. Players need no Rust installation.

```text
git submodule update --init --recursive
python gcnllr/tools/title.py --title title.json build --quality release --disc <original.iso> --work-root <external-build-directory>
```

A local development build reached gameplay with four independently controlled
characters. Performance, sound and widescreen are under review.

## Controllers

On the launcher's Home page, Player 1's **Type** defaults to **GBA**.
**Input** selects a physical gamepad or keyboard. Leave unused players on
**None**. Each connected input gets its own GBA when you press Play.
For solo play without a handheld window, choose **Gamecube**. Players
2 through 4 remain hidden until you switch back to **GBA**.

Multiplayer always uses GBAs. Netplay ignores local port assignments
when connecting the handhelds. The host chooses whether everyone sees
only their own handheld or all four. Each machine runs every handheld.

The game sends its handheld program over the connected serial ports. Each
controller slot maps to the same numbered handheld. Use the D-pad or left
stick for movement, A, B, L, R and Start as labeled, and X or Z for Select.
In a handheld window, Ctrl+Home restores the default window layout.
The launcher profile keeps the last handheld layout between sessions.

Use **Mods** to choose **Main screen widescreen** and **Handheld widescreen**
independently before pressing Play. Both default to **Fit to screen**. Resize
each window to change its view. A fixed choice of **16:9**, **21:9** or
**32:9** keeps that shape when the window changes. The handheld choice
applies to all four players. Turn either mod off for its original framing.
The main view can show more of the room only where the map extends beyond
the original camera.

The main screen and GBAs have independent supersampling and frame
interpolation controls. GBA supersampling increases the internal rendering
scale for each visible handheld. GBA frame interpolation adds intermediate
views for camera and sprite motion on high-refresh displays. Both displays
start with 2x supersampling and interpolation enabled. The GameCube
display follows the display refresh rate. The game keeps its original
speed.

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

---

<p align="center">
  <sub><b>R.A.I.D. — Retro AI Development</b> · a Discord for AI-assisted retro reverse-engineering, decomp &amp; recomp</sub>
</p>

<p align="center">
  <a href="https://discord.gg/Ad9BwSzctP"><img src=".github/raid-discord.png" alt="Join the Retro AI Development (R.A.I.D.) Discord" width="200"></a>
</p>
