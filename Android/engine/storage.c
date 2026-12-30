#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Host flags are comparisons against the original JS types and identities. */
int external_storage_callerThread_x_int_function_result_validateLedger_x(
    int prm_storage_call_x_int_val_flag_hasRecord_x, int prm_storage_call_x_int_val_flag_isQueue_x,
    int prm_storage_call_x_int_val_flag_isPaused_x, int prm_storage_call_x_int_val_flag_isDraft_x) {
    return prm_storage_call_x_int_val_flag_hasRecord_x && prm_storage_call_x_int_val_flag_isQueue_x &&
           prm_storage_call_x_int_val_flag_isPaused_x && prm_storage_call_x_int_val_flag_isDraft_x;
}

int external_storage_callerThread_x_int_function_result_validateCabinet_x(
    int prm_storage_call_x_int_val_flag_isProject_x, int prm_storage_call_x_int_val_flag_isRoom_x,
    int prm_storage_call_x_int_val_flag_isCabinet_x, int prm_storage_call_x_int_val_flag_isPointList_x,
    int prm_storage_call_x_int_val_flag_isEventList_x, int prm_storage_call_x_int_val_flag_hasPhoto_x,
    int prm_storage_call_x_int_val_flag_isMode_x) {
    return prm_storage_call_x_int_val_flag_isProject_x && prm_storage_call_x_int_val_flag_isRoom_x &&
           prm_storage_call_x_int_val_flag_isCabinet_x && prm_storage_call_x_int_val_flag_isPointList_x &&
           prm_storage_call_x_int_val_flag_isEventList_x && prm_storage_call_x_int_val_flag_hasPhoto_x && prm_storage_call_x_int_val_flag_isMode_x;
}

int external_storage_callerThread_x_int_function_result_validateImage_x(
    int prm_storage_call_x_int_val_flag_isApplication_x, int prm_storage_call_x_int_val_flag_isSchema_x,
    int prm_storage_call_x_int_val_flag_isIntegrity_x, int prm_storage_call_x_int_val_flag_isForeignKey_x) {
    return prm_storage_call_x_int_val_flag_isApplication_x && prm_storage_call_x_int_val_flag_isSchema_x &&
           prm_storage_call_x_int_val_flag_isIntegrity_x && prm_storage_call_x_int_val_flag_isForeignKey_x;
}

/* -2 abort creation, -1 restore committed bytes, 0 no write, 1 full image, 2 WTP. */
int external_storage_callerThread_x_int_function_result_selectCommit_x(
    int prm_storage_call_x_int_val_flag_isFailed_x, int prm_storage_call_x_int_val_flag_isChanged_x,
    int prm_storage_call_x_int_val_flag_isPreviousImage_x, int prm_storage_call_x_int_val_flag_isPageBridge_x) {
    if (prm_storage_call_x_int_val_flag_isFailed_x) return prm_storage_call_x_int_val_flag_isPreviousImage_x ? -1 : -2;
    if (!prm_storage_call_x_int_val_flag_isChanged_x) return 0;
    return prm_storage_call_x_int_val_flag_isPreviousImage_x && prm_storage_call_x_int_val_flag_isPageBridge_x ? 2 : 1;
}

int external_storage_callerThread_x_int_function_result_validateRecord_x(
    int prm_storage_call_x_int_val_flag_isLocked_x, int prm_storage_call_x_int_val_flag_isCabinet_x, int prm_storage_call_x_int_val_flag_isDuplicate_x) {
    if (!prm_storage_call_x_int_val_flag_isLocked_x) return 0;
    if (!prm_storage_call_x_int_val_flag_isCabinet_x) return 1;
    return prm_storage_call_x_int_val_flag_isDuplicate_x ? 2 : 0;
}

/* 0 retain, 1 move only, 2 replace, 3 replace and mark installed. */
int external_storage_callerThread_x_int_function_result_selectCabinet_x(
    int prm_storage_call_x_int_val_flag_isSameContent_x, int prm_storage_call_x_int_val_flag_isSameRole_x,
    int prm_storage_call_x_int_val_flag_isSameVoltage_x, int prm_storage_call_x_int_val_flag_isLocked_x,
    int prm_storage_call_x_int_val_flag_isReordered_x, int prm_storage_call_x_int_val_flag_isInstalled_x) {
    if (prm_storage_call_x_int_val_flag_isSameContent_x && prm_storage_call_x_int_val_flag_isSameRole_x && prm_storage_call_x_int_val_flag_isSameVoltage_x)
        return prm_storage_call_x_int_val_flag_isLocked_x && prm_storage_call_x_int_val_flag_isReordered_x;
    return prm_storage_call_x_int_val_flag_isLocked_x && prm_storage_call_x_int_val_flag_isInstalled_x ? 3 : 2;
}

int external_storage_callerThread_x_int_function_result_acceptReceipt_x(
    int prm_storage_call_x_int_val_flag_isAccepted_x, int prm_storage_call_x_int_val_flag_isSameEvent_x,
    int prm_storage_call_x_int_val_flag_isSameCabinet_x, int prm_storage_call_x_int_val_flag_isSameRevision_x) {
    return prm_storage_call_x_int_val_flag_isAccepted_x && prm_storage_call_x_int_val_flag_isSameEvent_x &&
           prm_storage_call_x_int_val_flag_isSameCabinet_x && prm_storage_call_x_int_val_flag_isSameRevision_x;
}

void *external_storage_callerThread_transferred_void_functionPtr_result_allocateBuffer_byte(uint32_t prm_storage_call_x_u32_val_len_length_byte) {
    return malloc(prm_storage_call_x_u32_val_len_length_byte);
}

void external_storage_callerThread_x_void_function_x_deallocateBuffer_x(void *prm_storage_call_take_void_ptr_in_buffer_byte) {
    free(prm_storage_call_take_void_ptr_in_buffer_byte);
}

static void int_storage_call_write_integer_x_x_void_x(
    unsigned char *prm_storage_call_bor_uChr_ptr_out_destination_byte, uint32_t prm_storage_call_x_u32_val_in_number_x) {
    prm_storage_call_bor_uChr_ptr_out_destination_byte[0] = (unsigned char)(prm_storage_call_x_u32_val_in_number_x >> 24);
    prm_storage_call_bor_uChr_ptr_out_destination_byte[1] = (unsigned char)(prm_storage_call_x_u32_val_in_number_x >> 16);
    prm_storage_call_bor_uChr_ptr_out_destination_byte[2] = (unsigned char)(prm_storage_call_x_u32_val_in_number_x >> 8);
    prm_storage_call_bor_uChr_ptr_out_destination_byte[3] = (unsigned char)prm_storage_call_x_u32_val_in_number_x;
}

/* CRC-32/ISO-HDLC. Both the SQLite images and WTP prefix span whole words.
   Tables belong to this single-threaded Wasm instance. */
static uint32_t int_storage_call_calculate_checksum_x_x_u32_x(
    const unsigned char *prm_storage_call_bor_uChr_ptrC_in_source_byte, uint32_t prm_storage_call_x_u32_val_len_length_byte) {
    static uint32_t loc_storage_call_own_u32_arr4Arr256_stat_checksum_x[4][256];
    if (!loc_storage_call_own_u32_arr4Arr256_stat_checksum_x[0][1]) {
        for (uint32_t loc_storage_call_x_u32_val_idx_entry_elem = 0; loc_storage_call_x_u32_val_idx_entry_elem < 256; ++loc_storage_call_x_u32_val_idx_entry_elem) {
            uint32_t loc_storage_call_x_u32_val_stat_value_x = loc_storage_call_x_u32_val_idx_entry_elem;
            for (uint32_t loc_storage_call_x_u32_val_idx_slice_elem = 0; loc_storage_call_x_u32_val_idx_slice_elem < 4; ++loc_storage_call_x_u32_val_idx_slice_elem) {
                for (uint32_t loc_storage_call_x_u32_val_idx_bit_elem = 0; loc_storage_call_x_u32_val_idx_bit_elem < 8; ++loc_storage_call_x_u32_val_idx_bit_elem)
                    loc_storage_call_x_u32_val_stat_value_x = (loc_storage_call_x_u32_val_stat_value_x >> 1) ^ ((loc_storage_call_x_u32_val_stat_value_x & 1) ? UINT32_C(0xedb88320) : 0);
                loc_storage_call_own_u32_arr4Arr256_stat_checksum_x[loc_storage_call_x_u32_val_idx_slice_elem][loc_storage_call_x_u32_val_idx_entry_elem] = loc_storage_call_x_u32_val_stat_value_x;
            }
        }
    }
    uint32_t loc_storage_call_x_u32_val_stat_checksum_x = UINT32_MAX;
    for (uint32_t loc_storage_call_x_u32_val_off_offset_byte = 0; loc_storage_call_x_u32_val_off_offset_byte < prm_storage_call_x_u32_val_len_length_byte; loc_storage_call_x_u32_val_off_offset_byte += 4) {
        loc_storage_call_x_u32_val_stat_checksum_x =
            loc_storage_call_own_u32_arr4Arr256_stat_checksum_x[3][(loc_storage_call_x_u32_val_stat_checksum_x & 255) ^ prm_storage_call_bor_uChr_ptrC_in_source_byte[loc_storage_call_x_u32_val_off_offset_byte]] ^
            loc_storage_call_own_u32_arr4Arr256_stat_checksum_x[2][((loc_storage_call_x_u32_val_stat_checksum_x >> 8) & 255) ^ prm_storage_call_bor_uChr_ptrC_in_source_byte[loc_storage_call_x_u32_val_off_offset_byte+1]] ^
            loc_storage_call_own_u32_arr4Arr256_stat_checksum_x[1][((loc_storage_call_x_u32_val_stat_checksum_x >> 16) & 255) ^ prm_storage_call_bor_uChr_ptrC_in_source_byte[loc_storage_call_x_u32_val_off_offset_byte+2]] ^
            loc_storage_call_own_u32_arr4Arr256_stat_checksum_x[0][(loc_storage_call_x_u32_val_stat_checksum_x >> 24) ^ prm_storage_call_bor_uChr_ptrC_in_source_byte[loc_storage_call_x_u32_val_off_offset_byte+3]];
    }
    return ~loc_storage_call_x_u32_val_stat_checksum_x;
}

const char *external_storage_callerThread_borrowed_char_functionPtrConst_result_acquireSnapshotField_x(void) {
    return "t_project_room t_cabinet t_mold_spec t_point_template t_pairing_point t_qr_rule t_operation_log";
}

uint32_t external_storage_callerThread_x_uint32T_function_offset_acquireImage_byte(uint32_t prm_storage_call_x_u32_val_len_image_byte) {
    return 28 + 4 * (prm_storage_call_x_u32_val_len_image_byte / 512);
}

/* Caller owns [previous | 28 + 4*floor(size/512) scratch | image].
   The packet replaces scratch and part of image, never previous. For page i,
   the output ends at most 24 + (i+1)*(page+4), before input page i+1.
   Result is packet bytes (zero on malformed sizes, before modifying the buffer). */
uint32_t external_storage_callerThread_x_uint32T_function_length_encodePageDelta_byte(
    unsigned char *prm_storage_call_bor_uChr_ptr_io_buffer_byte, uint32_t prm_storage_call_x_u32_val_len_previousImage_byte,
    uint32_t prm_storage_call_x_u32_val_len_image_byte) {
    if (prm_storage_call_x_u32_val_len_image_byte < 512 ||
        (uint64_t)prm_storage_call_x_u32_val_len_previousImage_byte + prm_storage_call_x_u32_val_len_image_byte + external_storage_callerThread_x_uint32T_function_offset_acquireImage_byte(prm_storage_call_x_u32_val_len_image_byte) > UINT32_MAX) return 0;
    unsigned char *loc_storage_call_bor_uChr_ptr_out_packet_byte = prm_storage_call_bor_uChr_ptr_io_buffer_byte + prm_storage_call_x_u32_val_len_previousImage_byte;
    const unsigned char *loc_storage_call_bor_uChr_ptrC_in_image_byte = loc_storage_call_bor_uChr_ptr_out_packet_byte + external_storage_callerThread_x_uint32T_function_offset_acquireImage_byte(prm_storage_call_x_u32_val_len_image_byte);
    uint32_t loc_storage_call_x_u32_val_len_page_byte = (uint32_t)loc_storage_call_bor_uChr_ptrC_in_image_byte[16] * 256 + loc_storage_call_bor_uChr_ptrC_in_image_byte[17];
    if (loc_storage_call_x_u32_val_len_page_byte == 1) loc_storage_call_x_u32_val_len_page_byte = 65536;
    if (loc_storage_call_x_u32_val_len_page_byte < 512 || (loc_storage_call_x_u32_val_len_page_byte & (loc_storage_call_x_u32_val_len_page_byte - 1)) ||
        prm_storage_call_x_u32_val_len_image_byte % loc_storage_call_x_u32_val_len_page_byte || prm_storage_call_x_u32_val_len_previousImage_byte % loc_storage_call_x_u32_val_len_page_byte) return 0;
    int_storage_call_write_integer_x_x_void_x(loc_storage_call_bor_uChr_ptr_out_packet_byte, 0x57545001);
    int_storage_call_write_integer_x_x_void_x(loc_storage_call_bor_uChr_ptr_out_packet_byte + 4, prm_storage_call_x_u32_val_len_previousImage_byte);
    int_storage_call_write_integer_x_x_void_x(loc_storage_call_bor_uChr_ptr_out_packet_byte + 8, int_storage_call_calculate_checksum_x_x_u32_x(prm_storage_call_bor_uChr_ptr_io_buffer_byte, prm_storage_call_x_u32_val_len_previousImage_byte));
    int_storage_call_write_integer_x_x_void_x(loc_storage_call_bor_uChr_ptr_out_packet_byte + 12, prm_storage_call_x_u32_val_len_image_byte);
    int_storage_call_write_integer_x_x_void_x(loc_storage_call_bor_uChr_ptr_out_packet_byte + 16, loc_storage_call_x_u32_val_len_page_byte);
    uint32_t loc_storage_call_x_u32_val_cnt_changedPage_elem = 0;
    uint32_t loc_storage_call_x_u32_val_off_position_byte = 24;
    for (uint32_t loc_storage_call_x_u32_val_off_offset_byte = 0; loc_storage_call_x_u32_val_off_offset_byte < prm_storage_call_x_u32_val_len_image_byte; loc_storage_call_x_u32_val_off_offset_byte += loc_storage_call_x_u32_val_len_page_byte) {
        if (loc_storage_call_x_u32_val_off_offset_byte < prm_storage_call_x_u32_val_len_previousImage_byte &&
            memcmp(prm_storage_call_bor_uChr_ptr_io_buffer_byte + loc_storage_call_x_u32_val_off_offset_byte, loc_storage_call_bor_uChr_ptrC_in_image_byte + loc_storage_call_x_u32_val_off_offset_byte, loc_storage_call_x_u32_val_len_page_byte) == 0) continue;
        int_storage_call_write_integer_x_x_void_x(loc_storage_call_bor_uChr_ptr_out_packet_byte + loc_storage_call_x_u32_val_off_position_byte, loc_storage_call_x_u32_val_off_offset_byte / loc_storage_call_x_u32_val_len_page_byte);
        memmove(loc_storage_call_bor_uChr_ptr_out_packet_byte + loc_storage_call_x_u32_val_off_position_byte + 4, loc_storage_call_bor_uChr_ptrC_in_image_byte + loc_storage_call_x_u32_val_off_offset_byte, loc_storage_call_x_u32_val_len_page_byte);
        loc_storage_call_x_u32_val_off_position_byte += loc_storage_call_x_u32_val_len_page_byte + 4;
        ++loc_storage_call_x_u32_val_cnt_changedPage_elem;
    }
    int_storage_call_write_integer_x_x_void_x(loc_storage_call_bor_uChr_ptr_out_packet_byte + 20, loc_storage_call_x_u32_val_cnt_changedPage_elem);
    int_storage_call_write_integer_x_x_void_x(loc_storage_call_bor_uChr_ptr_out_packet_byte + loc_storage_call_x_u32_val_off_position_byte, int_storage_call_calculate_checksum_x_x_u32_x(loc_storage_call_bor_uChr_ptr_out_packet_byte, loc_storage_call_x_u32_val_off_position_byte));
    return loc_storage_call_x_u32_val_off_position_byte + 4;
}
