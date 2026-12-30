#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The QL's ROMs: files in the machine's roms/ folder (emu_rom_read(),
 * ~/sdlemu/ql/roms), named as in esp32ql's roms/.
 */
typedef enum { ROM_JS, ROM_MINERVA, ROM_TRUMP, ROM_QUBIDE, ROM_COUNT } rom_id_t;

#define ROM_STORE_MAX   (48 * 1024)     /* the system ROM: $00000-$0BFFF */

const char *rom_store_name(rom_id_t id);    /* "js.rom" */
uint32_t rom_store_size(rom_id_t id);       /* 48 KB, the Trump Card's 32 */

/* The ROM into buf (rom_store_size() bytes, the rest past a shorter image
 * $FF); false if there's none
 */
bool rom_store_load(rom_id_t id, uint8_t *buf);
/* Whether the last load came from the SD card (on the Pi: always, the data
 * folder)
 */
bool rom_store_from_sd(rom_id_t id);
