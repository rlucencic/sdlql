<h1 align="center">sdlql</h1>

<p align="center">
  <b>A Sinclair QL in an SDL 3 window on Linux or macOS.</b><br>
  68008, the JS or Minerva ROM, 128 or 640 KB, Microdrives, and floppy disks on a Miracle Trump Card.
</p>

<p align="center">
  <img alt="Raspberry Pi 5" src="https://img.shields.io/badge/Raspberry%20Pi-5-c51a4a">
  <img alt="Linux arm64 and amd64" src="https://img.shields.io/badge/Linux-arm64%20%7C%20amd64-333">
  <img alt="macOS arm64" src="https://img.shields.io/badge/macOS-arm64-333">
  <img alt="SDL 3" src="https://img.shields.io/badge/SDL-3-1d4ed8">
  <img alt="68008" src="https://img.shields.io/badge/CPU-Musashi%2068008-555">
  <img alt="MIT licence" src="https://img.shields.io/badge/licence-MIT-green">
</p>

<p align="center">
  <b>Work in progress:</b> not everything has been tested, and games and demos may or may not
  work satisfactorily.
</p>

<p align="center">
  <img alt="Psion Quill 2.35 loaded from a Microdrive cartridge image, with a document saved in an earlier run loaded back: Written in Quill on sdlql, the Raspberry Pi 5" src="docs/images/quill.png" width="49%">
  <img alt="Minerva's SuperBASIC: DATE$ from the computer's clock, and a line received on SER1 from a TCP client" src="docs/images/minerva-serial.png" width="49%">
  <br>
  <sub>Psion Quill with a document saved and loaded back from its cartridge; Minerva's SuperBASIC
  reading the clock and a line from SER1 over TCP.</sub>
</p>

sdlql runs [esp32ql](https://github.com/rlucencic/esp32ql)'s Sinclair QL on 64-bit Linux (arm64 and amd64) and Apple Silicon macOS. SDL 3 provides the window, sound and input. The machine is the
same code as on the ESP32 boards: esp32ql's platform-independent core and
[esp32emu](https://github.com/rlucencic/esp32emu)'s CPU core, on
[sdlemu](https://github.com/rlucencic/sdlemu), the family's desktop runtime: a setup
screen in the window, sound, the host's keyboard, a web page on your network and a
console.

It belongs to the SDL desktop family of the ESP32 emulators:
[sdlzx](https://github.com/rlucencic/sdlzx) (ZX Spectrum),
[sdlcpc](https://github.com/rlucencic/sdlcpc) (Amstrad CPC),
[sdlcbm](https://github.com/rlucencic/sdlcbm) (Commodore 64 and 128),
[sdlcoco](https://github.com/rlucencic/sdlcoco) (Tandy Color Computer 2 and 3),
[sdlgs](https://github.com/rlucencic/sdlgs) (Apple IIGS),
[sdlmsx](https://github.com/rlucencic/sdlmsx) (MSX1 and MSX2),
[sdlxl](https://github.com/rlucencic/sdlxl) (Atari 800XL and 130XE),
[sdlste](https://github.com/rlucencic/sdlste) (Atari STE),
[sdlpc](https://github.com/rlucencic/sdlpc) (IBM PC/XT and PC/AT),
[sdlmac](https://github.com/rlucencic/sdlmac) (Macintosh Plus, SE, Classic),
[sdlmac2](https://github.com/rlucencic/sdlmac2) (Macintosh LC and II),
[sdlmac3](https://github.com/rlucencic/sdlmac3) (Macintosh LC II and LC III),
[sdlarc](https://github.com/rlucencic/sdlarc) (Acorn Archimedes),
[sdlami](https://github.com/rlucencic/sdlami) (Amiga 500, 2000, 600, 1200),
[sdlelectron](https://github.com/rlucencic/sdlelectron) (Acorn Electron),
[sdloric](https://github.com/rlucencic/sdloric) (Oric Atmos),
[sdlcoupe](https://github.com/rlucencic/sdlcoupe) (SAM Coupé),
[sdlpcw](https://github.com/rlucencic/sdlpcw) (Amstrad PCW).

## Features

**The machine**
- 68008 at 7.5 MHz ([Musashi](https://github.com/kstenerud/Musashi)'s 68000 with the QL's 8-bit
  bus: a word costs two byte cycles), the ZX8301's contention on the on-board RAM: programs run
  at a QL's speed. Full speed on the Pi 5 with 1-2% of one core
- The JS ROM (QDOS 1.10 and SuperBASIC) or Minerva 1.98, chosen on the setup screen
- 128 KB, or 640 KB with a 512 KB expansion
- The ZX8301's display: mode 4 (512 × 256, four colours) and mode 8 (256 × 256, eight colours,
  flashing)
- The IPC (the 8049): the keyboard, and BEEP made as the IPC makes it, so pitches and lengths
  come out as on a QL
- The QL's clock follows the computer's; set it with SDATE or ADATE and the difference is kept

**Drives**
- **Microdrives** MDV1_ and MDV2_ with QLay cartridge images (`.mdv`, the format of the QL
  software collections): FORMAT, SAVE, LOAD, DIR, and cartridges booting their `BOOT` program
- **Floppy disks** on a Miracle Trump Card (setup screen: Floppy): FLP1_ and FLP2_ take 720 KB
  images (`.img`); its ROM brings the FLP_ driver, RAM disks and Toolkit 2
- **New blank cartridges and disks** from the setup screen or the web page
- **QL software from the web page**: drop QL files, folders or zips on it and they go onto a
  new cartridge and a new floppy disk, made in your browser; executables keep their QDOS headers

**Serial ports**
- SER1 and SER2 as TCP ports 2301 and 2302: what the QL prints to a `ser1` channel goes to
  whoever is connected (`nc <the computer> 2301`), and what they send the QL receives
  (`LOAD ser1z`)

**Around it**
- **A window** of its own on the Pi's desktop (X11 or Wayland), resizable, full screen
  with Ctrl+Alt+F; the picture in the QL's shape (512 × 256 on a 4:3 screen), smoothly scaled
- **Setup screen** in the window, first thing at start and any time with Ctrl+Alt+M:
  ROM, memory, the Trump Card, the sound's volume, the drives and their images (insert, eject,
  new blank ones), Start / Back / Restart, Reset
- **The computer's keyboard**: keys by position, as the boards' Bluetooth keyboards
- **Web page** at `http://<the Pi>:8080/`: drop images, QL files or ZIP files onto it, insert
  them, make blank ones, and watch the machine and its drives live
- **Sound** through SDL (PipeWire, PulseAudio or ALSA), the machine paced by the clock
- **Console** on the terminal and on `127.0.0.1:6400`: keys, typing, drives, screenshots

<p align="center">
  <img src="docs/images/setup.png" width="80%" alt="The setup screen in the window: ROM JS or Minerva, Memory 128 KB or 640 KB, Floppy None or Trump Card, the sound, Drives and Start">
  <br><sub>The setup screen in the window, before the QL starts</sub>
</p>

## Getting started

### 1. What you need

- 64-bit Linux (including Raspberry Pi 5), Apple Silicon macOS, or Windows x64 or ARM64
  (Visual Studio's C compiler) with SDL 3.4 or newer. See [desktop build dependencies](https://github.com/rlucencic/sdlemu#building).
- [esp32emu](https://github.com/rlucencic/esp32emu), [sdlemu](https://github.com/rlucencic/sdlemu)
  and [esp32ql](https://github.com/rlucencic/esp32ql), cloned next to this project
- The ROMs (below)

### 2. Build

```sh
git clone https://github.com/rlucencic/esp32emu.git
git clone https://github.com/rlucencic/sdlemu.git
git clone https://github.com/rlucencic/esp32ql.git
git clone https://github.com/rlucencic/sdlql.git && cd sdlql
cmake -S . -B build -G Ninja && cmake --build build
```

### 3. ROMs

In the data folder's `ql/roms/` (`~/sdlemu/ql/roms`), named as in esp32ql's
[roms/README.md](https://github.com/rlucencic/esp32ql/blob/main/roms/README.md), which says
where to get them: `js.rom` (the JS ROM), `minerva.rom` (Minerva 1.98), and `trumpcard.rom` for
the Trump Card. Only the ones you want are needed. Not part of this repository.

### 4. First start

1. `build/sdlql`: the setup screen opens in a window.
2. Choose the ROM and click **Start**; at the F1/F2 prompt press F1 (a monitor) or F2 (a TV).
3. Put cartridges and disk images into `~/sdlemu/ql/`, drop them on the window or the web page,
   and insert them on the setup screen's **Drives** page.

## Using it

| To | Do |
|---|---|
| Get back to the setup screen | Ctrl+Alt+M (the machine waits meanwhile) |
| Full screen | Ctrl+Alt+F |
| Run as fast as it goes (warp) | Ctrl+Alt+W, again for real speed: a floppy's FORMAT in seconds |
| Take a screenshot | Ctrl+Alt+S (into `~/sdlemu/screenshots`), or the console's `s` |
| Insert an image | The setup screen's **Drives** page, drop it on the window or the web page, or name it on the command line: `build/sdlql quill.mdv` |
| Start straight into the machine | `build/sdlql -S`, with the setup screen's rows as `--choice`: `build/sdlql -S --choice ROM=Minerva` |
| Talk to SER1 | `nc <the computer> 2301` (SER2: 2302); in SuperBASIC `OPEN #3,ser1` |

Images live in `~/sdlemu/ql/`, settings in `~/.config/sdlemu/settings.ini`; the inserted
images are remembered across starts. `build/sdlql --help` lists the options.

Keyboard, by position (a US / Apple ISO layout): `` ` `` is £, Backspace is CTRL+←, Delete is CTRL+→,
F6-F10 are SHIFT+F1-F5, Pause or F12 is CTRL+SPACE (break; F12 avoids macOS's Ctrl+Space shortcut). A gamepad gives keys, as the QL's joystick
ports do: the d-pad or the left stick the cursor keys, A and X SPACE, B, Y and Start ENTER, Back ESC.

## How it works

```mermaid
flowchart LR
  subgraph emu [Emulation thread]
    EMU["Emulation<br>68008 · ZX8301 · ZX8302 · IPC<br>Microdrives · Trump Card"]
  end
  subgraph main [Main thread]
    WIN["Window · setup screen<br>SDL 3"]
  end
  subgraph others [Other threads]
    WEB[Web page :8080]
    CON[Console :6400]
    SER[SER1 :2301 · SER2 :2302]
  end
  EMU -- picture --> WIN
  EMU -- sound --> SND[SDL audio]
  WIN -- keys --> EMU
  SER <--> EMU
  DATA[("~/sdlemu<br>ql · ql/roms")]
  EMU <--> DATA
  WEB <--> DATA
```

- **[esp32ql](https://github.com/rlucencic/esp32ql)'s `components/ql`**: the QL, platform
  independent: the same code runs on the ESP32 boards.
- **`src/`**: the glue, esp32ql's `main/` ported: memory, ROMs, settings, keyboard map, drives,
  the serial ports and status.
- **[sdlemu](https://github.com/rlucencic/sdlemu)**: the window, the setup screen, sound,
  input, the web page, the console, the data folder and the settings.
- **[esp32emu](https://github.com/rlucencic/esp32emu)**: the CPU core (Musashi).

## Development

```sh
../sdlemu/tools/pi.sh sdlql build         # from another computer: sync to the Pi, build there
../sdlemu/tools/pi.sh sdlql run           # its window on this computer (ssh -C -Y)
../sdlemu/tools/pi.sh sdlql headless      # no window: drive it through the console
../sdlemu/tools/console.sh i 'k 57' 'T PRINT 2+2\n' 's /tmp/shot.png'
```

`CLAUDE.md` has the details: the layout, how it was ported, the checks; esp32ql's own
`CLAUDE.md` has the machine's.

## Limitations

- Checked on the Pi through its console and screenshots: the JS ROM and Minerva to SuperBASIC,
  Quill from a cartridge with a document saved and loaded back after a restart, a floppy
  formatted and a program saved and run from it, SER1 both ways. Not yet by hand in the window,
  with the sound heard, or with much software.
- Over X forwarding (`ssh -Y`) every changed picture crosses the network.
- No QL network (NET_).

## Credits

- [Musashi](https://github.com/kstenerud/Musashi) by Karl Stenerud (MIT licence), in esp32emu
- The QL's ROMs: Sinclair Research's QDOS and SuperBASIC (Tony Tebby, Jan Jones and others);
  Minerva by Laurence Reeves. The Trump Card's ROM: Miracle Systems, with Tony Tebby's Toolkit 2
  (QJump). None of them are part of this repository
- The QL's hardware as described in Sinclair's QL Technical Guide and the QL community's
  documentation (Dilwyn Jones's site, sinclairql.net)
- [SDL](https://libsdl.org) 3 for the window, the sound and the input

## Licence

[MIT](LICENSE). The ROMs are not covered by it.
