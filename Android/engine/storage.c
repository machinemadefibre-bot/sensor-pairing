#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Host flags are comparisons against the original JS types and identities. */
int storage_validate_ledger(int hasRecord, int isQueue, int isPaused, int isDraft) {
    return hasRecord && isQueue && isPaused && isDraft;
}

int storage_validate_cabinet(int isProject, int isRoom, int isCabinet, int isPointList, int isEventList,
                             int hasPhoto, int isMode) {
    return isProject && isRoom && isCabinet && isPointList && isEventList && hasPhoto && isMode;
}

int storage_validate_image(int isApplication, int isSchema, int isIntegrity, int isForeignKey) {
    return isApplication && isSchema && isIntegrity && isForeignKey;
}

/* -2 abort creation, -1 restore committed bytes, 0 no write, 1 full image, 2 WTP. */
int storage_select_commit(int isFailed, int isChanged, int isPreviousImage, int isPageBridge) {
    if (isFailed)
        return isPreviousImage ? -1 : -2;
    if (!isChanged)
        return 0;
    return isPreviousImage && isPageBridge ? 2 : 1;
}

int storage_validate_record(int isLocked, int isCabinet, int isDuplicate) {
    if (!isLocked)
        return 0;
    if (!isCabinet)
        return 1;
    return isDuplicate ? 2 : 0;
}

/* 0 retain, 1 move only, 2 replace, 3 replace and mark installed. */
int storage_select_cabinet(int isSameContent, int isSameRole, int isSameVoltage, int isLocked,
                           int isReordered, int isInstalled) {
    if (isSameContent && isSameRole && isSameVoltage)
        return isLocked && isReordered;
    return isLocked && isInstalled ? 3 : 2;
}

int storage_accept_receipt(int isAccepted, int isSameEvent, int isSameCabinet, int isSameRevision) {
    return isAccepted && isSameEvent && isSameCabinet && isSameRevision;
}

void *storage_allocate_buffer_give_byte(uint32_t length_byte) {
    return malloc(length_byte);
}

void storage_free_buffer(void *take_buffer_byte) {
    free(take_buffer_byte);
}

static void write_integer(unsigned char *bor_destination_byte, uint32_t number) {
    bor_destination_byte[0] = (unsigned char)(number >> 24);
    bor_destination_byte[1] = (unsigned char)(number >> 16);
    bor_destination_byte[2] = (unsigned char)(number >> 8);
    bor_destination_byte[3] = (unsigned char)number;
}

/* CRC-32/ISO-HDLC. Both the SQLite images and WTP prefix span whole words.
   Tables belong to this single-threaded Wasm instance. */
static uint32_t calculate_checksum(const unsigned char *bor_source_byte, uint32_t length_byte) {
    static uint32_t own_checksumTable[4][256];
    if (!own_checksumTable[0][1]) {
        for (uint32_t entryIndex_elem = 0; entryIndex_elem < 256; ++entryIndex_elem) {
            uint32_t value = entryIndex_elem;
            for (uint32_t sliceIndex_elem = 0; sliceIndex_elem < 4; ++sliceIndex_elem) {
                for (uint32_t bitIndex_elem = 0; bitIndex_elem < 8; ++bitIndex_elem)
                    value = (value >> 1) ^ ((value & 1) ? UINT32_C(0xedb88320) : 0);
                own_checksumTable[sliceIndex_elem][entryIndex_elem] = value;
            }
        }
    }
    uint32_t checksum = UINT32_MAX;
    for (uint32_t offset_byte = 0; offset_byte < length_byte; offset_byte += 4) {
        checksum = own_checksumTable[3][(checksum & 255) ^ bor_source_byte[offset_byte]] ^
                   own_checksumTable[2][((checksum >> 8) & 255) ^ bor_source_byte[offset_byte + 1]] ^
                   own_checksumTable[1][((checksum >> 16) & 255) ^ bor_source_byte[offset_byte + 2]] ^
                   own_checksumTable[0][(checksum >> 24) ^ bor_source_byte[offset_byte + 3]];
    }
    return ~checksum;
}

const char *storage_get_snapshotField_bor_byte(void) {
    return "t_project_room t_cabinet t_mold_spec t_point_template t_pairing_point t_qr_rule t_operation_log";
}

uint32_t storage_get_imageOffset_byte(uint32_t imageLength_byte) {
    return 28 + 4 * (imageLength_byte / 512);
}

/* Caller owns [previous | 28 + 4*floor(size/512) scratch | image].
   The packet replaces scratch and part of image, never previous. For page i,
   the output ends at most 24 + (i+1)*(page+4), before input page i+1.
   Result is packet bytes (zero on malformed sizes, before modifying the buffer). */
uint32_t storage_encode_pageDelta_byte(unsigned char *bor_buffer_byte, uint32_t previousImageLength_byte,
                                       uint32_t imageLength_byte) {
    if (imageLength_byte < 512 || (uint64_t)previousImageLength_byte + imageLength_byte +
                                          storage_get_imageOffset_byte(imageLength_byte) >
                                      UINT32_MAX)
        return 0;
    unsigned char *bor_packet_byte = bor_buffer_byte + previousImageLength_byte;
    const unsigned char *bor_image_byte = bor_packet_byte + storage_get_imageOffset_byte(imageLength_byte);
    uint32_t pageLength_byte = (uint32_t)bor_image_byte[16] * 256 + bor_image_byte[17];
    if (pageLength_byte == 1)
        pageLength_byte = 65536;
    if (pageLength_byte < 512 || (pageLength_byte & (pageLength_byte - 1)) ||
        imageLength_byte % pageLength_byte || previousImageLength_byte % pageLength_byte)
        return 0;
    write_integer(bor_packet_byte, 0x57545001);
    write_integer(bor_packet_byte + 4, previousImageLength_byte);
    write_integer(bor_packet_byte + 8, calculate_checksum(bor_buffer_byte, previousImageLength_byte));
    write_integer(bor_packet_byte + 12, imageLength_byte);
    write_integer(bor_packet_byte + 16, pageLength_byte);
    uint32_t changedPageCount_page = 0;
    uint32_t position_byte = 24;
    for (uint32_t offset_byte = 0; offset_byte < imageLength_byte; offset_byte += pageLength_byte) {
        if (offset_byte < previousImageLength_byte &&
            memcmp(bor_buffer_byte + offset_byte, bor_image_byte + offset_byte, pageLength_byte) == 0)
            continue;
        write_integer(bor_packet_byte + position_byte, offset_byte / pageLength_byte);
        memmove(bor_packet_byte + position_byte + 4, bor_image_byte + offset_byte, pageLength_byte);
        position_byte += pageLength_byte + 4;
        ++changedPageCount_page;
    }
    write_integer(bor_packet_byte + 20, changedPageCount_page);
    write_integer(bor_packet_byte + position_byte, calculate_checksum(bor_packet_byte, position_byte));
    return position_byte + 4;
}
