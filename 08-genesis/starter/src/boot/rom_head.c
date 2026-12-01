#include <genesis.h>

/*
 * ROM header for FIRST LEAP. Field widths are fixed by the Genesis
 * header format (SGDK sys.h ROMHeader): 16, 48, 48, 14, 16, 12, 40, 16.
 * Strings shorter than their field are space padded here, as in the
 * SGDK sample header, rather than left zero padded.
 */
__attribute__((externally_visible))
const ROMHeader rom_header = {
    "SEGA MEGA DRIVE ",
    "(C)MYFG 2026    ",
    "FIRST LEAP                                      ",
    "FIRST LEAP                                      ",
    "GM 00000001-00",
    0x000,
    "JD              ",
    0x00000000,
    0x000FFFFF,
    0xE0FF0000,
    0xE0FFFFFF,
    "RA",
    0xF820,
    0x00200000,
    0x0020FFFF,
    "            ",
    "FIRST LEAP - A RUN AND JUMP STARTER    ",
    "JUE             "
};
