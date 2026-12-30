#include <stdio.h>
#include <string.h>
#include "emu/emu.h"
#include "rom_store.h"

static const struct {
    const char *name;
    uint32_t size, min;                 /* min: a shorter file isn't this ROM */
} roms[ROM_COUNT] = {
    [ROM_JS] = { "js.rom", 48 * 1024, 32 * 1024 },
    [ROM_MINERVA] = { "minerva.rom", 48 * 1024, 32 * 1024 },
    [ROM_TRUMP] = { "trumpcard.rom", 32 * 1024, 16 * 1024 },
    [ROM_QUBIDE] = { "qubide.rom", 16 * 1024, 8 * 1024 },
};

const char *rom_store_name(rom_id_t id)
{
    return id < ROM_COUNT ? roms[id].name : "";
}

uint32_t rom_store_size(rom_id_t id)
{
    return id < ROM_COUNT ? roms[id].size : 0;
}

/* A system ROM: a 68000 reset vector with the PC inside it; an expansion
 * ROM (the Trump Card's): QDOS's $4AFB0001 at its start
 */
static bool plausible(rom_id_t id, const uint8_t *p)
{
    if (id == ROM_TRUMP || id == ROM_QUBIDE) {
        return p[0] == 0x4A && p[1] == 0xFB && p[2] == 0x00 && p[3] == 0x01;
    }
    uint32_t pc = ((uint32_t)p[4] << 24) | (p[5] << 16) | (p[6] << 8) | p[7];
    bool ff = true, zero = true;
    for (int i = 0; i < 64; i++) {
        ff &= p[i] == 0xFF;
        zero &= p[i] == 0x00;
    }
    return !ff && !zero && pc >= 8 && pc < roms[id].size && (pc & 1) == 0;
}

bool rom_store_load(rom_id_t id, uint8_t *buf)
{
    if (id >= ROM_COUNT) {
        return false;
    }
    memset(buf, 0xFF, roms[id].size);
    long n = emu_rom_read(roms[id].name, buf, roms[id].size);
    return n >= (long)roms[id].min && plausible(id, buf);
}

bool rom_store_from_sd(rom_id_t id)
{
    return id < ROM_COUNT;
}
