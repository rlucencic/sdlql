# sdlql: the Sinclair QL on Linux and macOS through SDL 3

esp32ql's QL (`../esp32ql/components/ql`, platform independent) on the
sdlemu runtime (`../sdlemu`, its CLAUDE.md: the workflow, the Pi, the
lessons), the 68008 (Musashi's 68000, no options, as esp32ql's sdkconfig)
esp32emu's. The machine's own behaviour, lessons and tests are esp32ql's
CLAUDE.md; this project is the glue.

## Layout

| Path | What |
|---|---|
| `src/main.c` | The QL as an `emu_machine_t`: esp32ql's `main/main.c` through `../sdlemu/tools/port_glue.py` and `port_finish.py`, then by hand: no opcode table copies (sdlste's lesson), the ROM messages, "the computer's" clock, the web script built in, `shutdown()` writes the cartridges and disks back and keeps a clock just set |
| `src/serial.c` | esp32ql's SER1/SER2 on TCP ports 2301/2302: a thread for the FreeRTOS task, POSIX sockets for lwIP's (every interface, as the web page) |
| `src/keymap.c`, `src/settings.c` | esp32ql's, through `port_glue.py` (`emu/log.h`, `emu/nvs.h`: section `ql`) |
| `src/rom_store.c` | By hand: `js.rom`, `minerva.rom`, `trumpcard.rom` in `~/sdlemu/ql/roms/` (`emu_rom_read()`), esp32ql's plausibility checks |
| `CMakeLists.txt` | The core's sources globbed (`CONFIGURE_DEPENDS`); `QL_WALL_CLOCK`; `sdlemu_embed()` builds in esp32ql's `main/web/qlfiles.js` as `qlfiles_js` |

Keep `src/main.c` in step with esp32ql's `main/main.c` (sdlemu's
CLAUDE.md, "Following the siblings"); `serial.c` with its `main/serial.c`.

The core's `#ifndef ESP_PLATFORM` parts are its host test build's: its
clock (`io.c`) counts the emulated time from the start (runs repeat,
benchmarks measure the QL); `QL_WALL_CLOCK` gives the boards' instead,
`time(NULL)`, so the QL's clock is the computer's (UTC, as on the boards)
plus what SDATE/ADATE set. `ql_debug_flp`, `ql_debug_beep` and
`ql_debug_keys` are the core's own.

## Build, run, check

```sh
../sdlemu/tools/pi.sh sdlql build
../sdlemu/tools/pi.sh sdlql headless     # or run: the window here
../sdlemu/tools/console.sh i 'k 57' 'T PRINT 2+2\n'
../sdlemu/tools/pi.sh sdlql shot out.png
```

Console: the runtime's (`h`) and esp32ql's: `k <n>` tap matrix key n (57
F1, 60 F3, 35 S, 24 L), `K <n> 0|1`, `T <text>` (`\n` ENTER; leading
spaces dropped), `R <rom> [memory] [floppy]`, `H 0|1` log the keys.

With the Trump Card the F1/F2 prompt comes after its RAM test (~14 s with
JS): an F1 sooner is lost. Keys typed while FORMAT runs are lost too (a
floppy's takes ~a minute of QL time: `warp on` across it). A cartridge
remembered in MDV1_ boots at F1: eject it (`DELETE /api/drive/1`) for
SuperBASIC. The web API's drives count from 1; `/api/new?size=174930`
makes a cartridge, `737280` a floppy disk, and returns the plain name.

Checked on the Pi (2026-11-29, headless, a scratch data folder and
settings file):
- JS with the Trump Card to the F1/F2 prompt, F1, `PRINT 2+2`: 4; 50
  frames a second at 1-2% of a core, warp 139 times real time; the
  machine card's rows.
- Minerva to SuperBASIC; `PRINT DATE$` the computer's UTC time.
- A blank cartridge from the web API in MDV1_, `FORMAT mdv1_quill`:
  "231/253 sectors"; `../esp32ql/tools/mdvtool.py add` of the djw Psion
  page's `qui235m.zip`; F1 booted Quill 2.35 from it; a sentence typed,
  saved (F3 S `mdv1_sdlql`), written back (`mdvtool.py ls`:
  `sdlql_doc`); in a new process Quill again, F3 L `mdv1_sdlql`: the
  sentence back.
- A blank 720 KB disk in FLP1_, `FORMAT flp1_test` (in warp): "1440/1440
  sectors"; a program saved, `DIR flp1_`; in a new process `LRUN
  flp1_hello` ran it.
- SER1: a TCP client on 2301 got `PRINT #3` from the QL, and the QL's
  `INPUT #3,a$` the client's line.
- `/machine.js`: qlfiles.js whole.

Not yet: the window by hand, the keyboard by hand, sound heard, the web
page's packer in a browser, games.
