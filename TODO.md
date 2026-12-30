# sdlql to-do

## Roadmap (2026-12-30)

- [x] Add QL Network (`NET1_`) over UDP between emulator instances. (Done 2026-12-30: ZX8302 network TX/RX hooks in `esp32ql/io.c` wired to non-blocking UDP socket port 2335 / `QL_NET_PORT` / `QL_NET_PEER` in `sdlql`.)
- [x] Add hard-disk / QubIDE interface. (Done 2026-12-30: QubIDE 16 KB ROM at `$0C000` and ATA/IDE register window at `$0FF00-$0FFFF` in `esp32ql/mem.c`, `qubide.rom` loader and `WIN1_` `.win`/`.hdf` drive in `sdlql`.)
