/* CRC-16/MODBUS. Each entry advances four reflected bits with 0xa001.
   Two lookups per byte, no setup or mutable state. */
static unsigned update_crc16(unsigned checksum, unsigned char value_byte) {
    static const unsigned short remainderTable[16] = {
        0x0000, 0xcc01, 0xd801, 0x1400, 0xf001, 0x3c00, 0x2800, 0xe401,
        0xa001, 0x6c00, 0x7800, 0xb401, 0x5000, 0x9c01, 0x8801, 0x4400,
    };
    checksum ^= value_byte;
    checksum = (checksum >> 4) ^ remainderTable[checksum & 15];
    return (checksum >> 4) ^ remainderTable[checksum & 15];
}

/* Caller lends a frame with two writable bytes after the UTF-8 payload.
   No allocation or retained pointer. All 16-bit results are valid. */
unsigned gateway_append_crc16(unsigned char *bor_frame_byte, unsigned payloadLength_byte) {
    unsigned checksum = 0xffff;
    for (unsigned offset_byte = 0; offset_byte < payloadLength_byte; ++offset_byte)
        checksum = update_crc16(checksum, bor_frame_byte[offset_byte]);
    bor_frame_byte[payloadLength_byte] = (unsigned char)checksum;
    bor_frame_byte[payloadLength_byte + 1] = (unsigned char)(checksum >> 8);
    return checksum;
}
