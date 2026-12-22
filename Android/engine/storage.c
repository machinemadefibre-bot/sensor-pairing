#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Host flags are comparisons against the original JS types and identities. */
int external_storage_callerThread_x_int_function_result_validateLedger_x(
    int parameter_storage_callerThread_x_int_value_flag_records_x, int parameter_storage_callerThread_x_int_value_flag_queue_x,
    int parameter_storage_callerThread_x_int_value_flag_paused_x, int parameter_storage_callerThread_x_int_value_flag_draft_x) {
    return parameter_storage_callerThread_x_int_value_flag_records_x && parameter_storage_callerThread_x_int_value_flag_queue_x &&
           parameter_storage_callerThread_x_int_value_flag_paused_x && parameter_storage_callerThread_x_int_value_flag_draft_x;
}

int external_storage_callerThread_x_int_function_result_validateCabinet_x(
    int parameter_storage_callerThread_x_int_value_flag_project_x, int parameter_storage_callerThread_x_int_value_flag_room_x,
    int parameter_storage_callerThread_x_int_value_flag_cabinet_x, int parameter_storage_callerThread_x_int_value_flag_points_x,
    int parameter_storage_callerThread_x_int_value_flag_events_x, int parameter_storage_callerThread_x_int_value_flag_photos_x,
    int parameter_storage_callerThread_x_int_value_flag_mode_x) {
    return parameter_storage_callerThread_x_int_value_flag_project_x && parameter_storage_callerThread_x_int_value_flag_room_x &&
           parameter_storage_callerThread_x_int_value_flag_cabinet_x && parameter_storage_callerThread_x_int_value_flag_points_x &&
           parameter_storage_callerThread_x_int_value_flag_events_x && parameter_storage_callerThread_x_int_value_flag_photos_x && parameter_storage_callerThread_x_int_value_flag_mode_x;
}

int external_storage_callerThread_x_int_function_result_validateImage_x(
    int parameter_storage_callerThread_x_int_value_flag_application_x, int parameter_storage_callerThread_x_int_value_flag_schema_x,
    int parameter_storage_callerThread_x_int_value_flag_integrity_x, int parameter_storage_callerThread_x_int_value_flag_foreignKey_x) {
    return parameter_storage_callerThread_x_int_value_flag_application_x && parameter_storage_callerThread_x_int_value_flag_schema_x &&
           parameter_storage_callerThread_x_int_value_flag_integrity_x && parameter_storage_callerThread_x_int_value_flag_foreignKey_x;
}

/* -2 abort creation, -1 restore committed bytes, 0 no write, 1 full image, 2 WTP. */
int external_storage_callerThread_x_int_function_result_selectCommit_x(
    int parameter_storage_callerThread_x_int_value_flag_failed_x, int parameter_storage_callerThread_x_int_value_flag_changed_x,
    int parameter_storage_callerThread_x_int_value_flag_previousImage_x, int parameter_storage_callerThread_x_int_value_flag_pageBridge_x) {
    if (parameter_storage_callerThread_x_int_value_flag_failed_x) return parameter_storage_callerThread_x_int_value_flag_previousImage_x ? -1 : -2;
    if (!parameter_storage_callerThread_x_int_value_flag_changed_x) return 0;
    return parameter_storage_callerThread_x_int_value_flag_previousImage_x && parameter_storage_callerThread_x_int_value_flag_pageBridge_x ? 2 : 1;
}

int external_storage_callerThread_x_int_function_result_validateRecord_x(
    int parameter_storage_callerThread_x_int_value_flag_locked_x, int parameter_storage_callerThread_x_int_value_flag_cabinet_x, int parameter_storage_callerThread_x_int_value_flag_duplicate_x) {
    if (!parameter_storage_callerThread_x_int_value_flag_locked_x) return 0;
    if (!parameter_storage_callerThread_x_int_value_flag_cabinet_x) return 1;
    return parameter_storage_callerThread_x_int_value_flag_duplicate_x ? 2 : 0;
}

/* 0 retain, 1 move only, 2 replace, 3 replace and mark installed. */
int external_storage_callerThread_x_int_function_result_selectCabinet_x(
    int parameter_storage_callerThread_x_int_value_flag_sameContent_x, int parameter_storage_callerThread_x_int_value_flag_sameRole_x,
    int parameter_storage_callerThread_x_int_value_flag_sameVoltage_x, int parameter_storage_callerThread_x_int_value_flag_locked_x,
    int parameter_storage_callerThread_x_int_value_flag_reordered_x, int parameter_storage_callerThread_x_int_value_flag_installed_x) {
    if (parameter_storage_callerThread_x_int_value_flag_sameContent_x && parameter_storage_callerThread_x_int_value_flag_sameRole_x && parameter_storage_callerThread_x_int_value_flag_sameVoltage_x)
        return parameter_storage_callerThread_x_int_value_flag_locked_x && parameter_storage_callerThread_x_int_value_flag_reordered_x;
    return parameter_storage_callerThread_x_int_value_flag_locked_x && parameter_storage_callerThread_x_int_value_flag_installed_x ? 3 : 2;
}

int external_storage_callerThread_x_int_function_result_acceptReceipt_x(
    int parameter_storage_callerThread_x_int_value_flag_accepted_x, int parameter_storage_callerThread_x_int_value_flag_sameEvent_x,
    int parameter_storage_callerThread_x_int_value_flag_sameCabinet_x, int parameter_storage_callerThread_x_int_value_flag_sameRevision_x) {
    return parameter_storage_callerThread_x_int_value_flag_accepted_x && parameter_storage_callerThread_x_int_value_flag_sameEvent_x &&
           parameter_storage_callerThread_x_int_value_flag_sameCabinet_x && parameter_storage_callerThread_x_int_value_flag_sameRevision_x;
}

void *external_storage_callerThread_transferred_void_functionPtr_result_allocateBuffer_byte(uint32_t parameter_storage_callerThread_x_uint32T_value_length_length_byte) {
    return malloc(parameter_storage_callerThread_x_uint32T_value_length_length_byte);
}

void external_storage_callerThread_x_void_function_x_deallocateBuffer_x(void *parameter_storage_callerThread_taken_void_ptr_input_buffer_byte) {
    free(parameter_storage_callerThread_taken_void_ptr_input_buffer_byte);
}

static void internal_storage_callerThread_x_void_function_x_writeInteger_x(
    unsigned char *parameter_storage_callerThread_borrowed_unsignedChar_ptr_output_destination_byte, uint32_t parameter_storage_callerThread_x_uint32T_value_input_number_x) {
    parameter_storage_callerThread_borrowed_unsignedChar_ptr_output_destination_byte[0] = (unsigned char)(parameter_storage_callerThread_x_uint32T_value_input_number_x >> 24);
    parameter_storage_callerThread_borrowed_unsignedChar_ptr_output_destination_byte[1] = (unsigned char)(parameter_storage_callerThread_x_uint32T_value_input_number_x >> 16);
    parameter_storage_callerThread_borrowed_unsignedChar_ptr_output_destination_byte[2] = (unsigned char)(parameter_storage_callerThread_x_uint32T_value_input_number_x >> 8);
    parameter_storage_callerThread_borrowed_unsignedChar_ptr_output_destination_byte[3] = (unsigned char)parameter_storage_callerThread_x_uint32T_value_input_number_x;
}

/* CRC-32/ISO-HDLC. Both the SQLite images and WTP prefix span whole words.
   Tables belong to this single-threaded Wasm instance. */
static uint32_t internal_storage_callerThread_x_uint32T_function_result_calculateChecksum_x(
    const unsigned char *parameter_storage_callerThread_borrowed_unsignedChar_ptrConst_input_source_byte, uint32_t parameter_storage_callerThread_x_uint32T_value_length_length_byte) {
    static uint32_t local_storage_callerThread_owned_uint32T_array4Array256_state_checksum_x[4][256];
    if (!local_storage_callerThread_owned_uint32T_array4Array256_state_checksum_x[0][1]) {
        for (uint32_t local_storage_callerThread_x_uint32T_value_index_entry_element = 0; local_storage_callerThread_x_uint32T_value_index_entry_element < 256; ++local_storage_callerThread_x_uint32T_value_index_entry_element) {
            uint32_t local_storage_callerThread_x_uint32T_value_state_value_x = local_storage_callerThread_x_uint32T_value_index_entry_element;
            for (uint32_t local_storage_callerThread_x_uint32T_value_index_slice_element = 0; local_storage_callerThread_x_uint32T_value_index_slice_element < 4; ++local_storage_callerThread_x_uint32T_value_index_slice_element) {
                for (uint32_t local_storage_callerThread_x_uint32T_value_index_bit_element = 0; local_storage_callerThread_x_uint32T_value_index_bit_element < 8; ++local_storage_callerThread_x_uint32T_value_index_bit_element)
                    local_storage_callerThread_x_uint32T_value_state_value_x = (local_storage_callerThread_x_uint32T_value_state_value_x >> 1) ^ ((local_storage_callerThread_x_uint32T_value_state_value_x & 1) ? UINT32_C(0xedb88320) : 0);
                local_storage_callerThread_owned_uint32T_array4Array256_state_checksum_x[local_storage_callerThread_x_uint32T_value_index_slice_element][local_storage_callerThread_x_uint32T_value_index_entry_element] = local_storage_callerThread_x_uint32T_value_state_value_x;
            }
        }
    }
    uint32_t local_storage_callerThread_x_uint32T_value_state_checksum_x = UINT32_MAX;
    for (uint32_t local_storage_callerThread_x_uint32T_value_offset_offset_byte = 0; local_storage_callerThread_x_uint32T_value_offset_offset_byte < parameter_storage_callerThread_x_uint32T_value_length_length_byte; local_storage_callerThread_x_uint32T_value_offset_offset_byte += 4) {
        local_storage_callerThread_x_uint32T_value_state_checksum_x =
            local_storage_callerThread_owned_uint32T_array4Array256_state_checksum_x[3][(local_storage_callerThread_x_uint32T_value_state_checksum_x & 255) ^ parameter_storage_callerThread_borrowed_unsignedChar_ptrConst_input_source_byte[local_storage_callerThread_x_uint32T_value_offset_offset_byte]] ^
            local_storage_callerThread_owned_uint32T_array4Array256_state_checksum_x[2][((local_storage_callerThread_x_uint32T_value_state_checksum_x >> 8) & 255) ^ parameter_storage_callerThread_borrowed_unsignedChar_ptrConst_input_source_byte[local_storage_callerThread_x_uint32T_value_offset_offset_byte+1]] ^
            local_storage_callerThread_owned_uint32T_array4Array256_state_checksum_x[1][((local_storage_callerThread_x_uint32T_value_state_checksum_x >> 16) & 255) ^ parameter_storage_callerThread_borrowed_unsignedChar_ptrConst_input_source_byte[local_storage_callerThread_x_uint32T_value_offset_offset_byte+2]] ^
            local_storage_callerThread_owned_uint32T_array4Array256_state_checksum_x[0][(local_storage_callerThread_x_uint32T_value_state_checksum_x >> 24) ^ parameter_storage_callerThread_borrowed_unsignedChar_ptrConst_input_source_byte[local_storage_callerThread_x_uint32T_value_offset_offset_byte+3]];
    }
    return ~local_storage_callerThread_x_uint32T_value_state_checksum_x;
}

const char *external_storage_callerThread_borrowed_char_functionPtrConst_result_acquireSnapshotField_x(void) {
    return "t_project_room t_cabinet t_mold_spec t_point_template t_pairing_point t_qr_rule t_operation_log";
}

uint32_t external_storage_callerThread_x_uint32T_function_offset_acquireImage_byte(uint32_t parameter_storage_callerThread_x_uint32T_value_length_image_byte) {
    return 28 + 4 * (parameter_storage_callerThread_x_uint32T_value_length_image_byte / 512);
}

/* Caller owns [previous | 28 + 4*floor(size/512) scratch | image].
   The packet replaces scratch and part of image, never previous. For page i,
   the output ends at most 24 + (i+1)*(page+4), before input page i+1.
   Result is packet bytes (zero on malformed sizes, before modifying the buffer). */
uint32_t external_storage_callerThread_x_uint32T_function_length_encodePageDelta_byte(
    unsigned char *parameter_storage_callerThread_borrowed_unsignedChar_ptr_inputOutput_buffer_byte, uint32_t parameter_storage_callerThread_x_uint32T_value_length_previousImage_byte,
    uint32_t parameter_storage_callerThread_x_uint32T_value_length_image_byte) {
    if (parameter_storage_callerThread_x_uint32T_value_length_image_byte < 512 ||
        (uint64_t)parameter_storage_callerThread_x_uint32T_value_length_previousImage_byte + parameter_storage_callerThread_x_uint32T_value_length_image_byte + external_storage_callerThread_x_uint32T_function_offset_acquireImage_byte(parameter_storage_callerThread_x_uint32T_value_length_image_byte) > UINT32_MAX) return 0;
    unsigned char *local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte = parameter_storage_callerThread_borrowed_unsignedChar_ptr_inputOutput_buffer_byte + parameter_storage_callerThread_x_uint32T_value_length_previousImage_byte;
    const unsigned char *local_storage_callerThread_borrowed_unsignedChar_ptrConst_input_image_byte = local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte + external_storage_callerThread_x_uint32T_function_offset_acquireImage_byte(parameter_storage_callerThread_x_uint32T_value_length_image_byte);
    uint32_t local_storage_callerThread_x_uint32T_value_length_page_byte = (uint32_t)local_storage_callerThread_borrowed_unsignedChar_ptrConst_input_image_byte[16] * 256 + local_storage_callerThread_borrowed_unsignedChar_ptrConst_input_image_byte[17];
    if (local_storage_callerThread_x_uint32T_value_length_page_byte == 1) local_storage_callerThread_x_uint32T_value_length_page_byte = 65536;
    if (local_storage_callerThread_x_uint32T_value_length_page_byte < 512 || (local_storage_callerThread_x_uint32T_value_length_page_byte & (local_storage_callerThread_x_uint32T_value_length_page_byte - 1)) ||
        parameter_storage_callerThread_x_uint32T_value_length_image_byte % local_storage_callerThread_x_uint32T_value_length_page_byte || parameter_storage_callerThread_x_uint32T_value_length_previousImage_byte % local_storage_callerThread_x_uint32T_value_length_page_byte) return 0;
    internal_storage_callerThread_x_void_function_x_writeInteger_x(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte, 0x57545001);
    internal_storage_callerThread_x_void_function_x_writeInteger_x(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte + 4, parameter_storage_callerThread_x_uint32T_value_length_previousImage_byte);
    internal_storage_callerThread_x_void_function_x_writeInteger_x(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte + 8, internal_storage_callerThread_x_uint32T_function_result_calculateChecksum_x(parameter_storage_callerThread_borrowed_unsignedChar_ptr_inputOutput_buffer_byte, parameter_storage_callerThread_x_uint32T_value_length_previousImage_byte));
    internal_storage_callerThread_x_void_function_x_writeInteger_x(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte + 12, parameter_storage_callerThread_x_uint32T_value_length_image_byte);
    internal_storage_callerThread_x_void_function_x_writeInteger_x(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte + 16, local_storage_callerThread_x_uint32T_value_length_page_byte);
    uint32_t local_storage_callerThread_x_uint32T_value_count_changedPage_element = 0;
    uint32_t local_storage_callerThread_x_uint32T_value_offset_position_byte = 24;
    for (uint32_t local_storage_callerThread_x_uint32T_value_offset_offset_byte = 0; local_storage_callerThread_x_uint32T_value_offset_offset_byte < parameter_storage_callerThread_x_uint32T_value_length_image_byte; local_storage_callerThread_x_uint32T_value_offset_offset_byte += local_storage_callerThread_x_uint32T_value_length_page_byte) {
        if (local_storage_callerThread_x_uint32T_value_offset_offset_byte < parameter_storage_callerThread_x_uint32T_value_length_previousImage_byte &&
            memcmp(parameter_storage_callerThread_borrowed_unsignedChar_ptr_inputOutput_buffer_byte + local_storage_callerThread_x_uint32T_value_offset_offset_byte, local_storage_callerThread_borrowed_unsignedChar_ptrConst_input_image_byte + local_storage_callerThread_x_uint32T_value_offset_offset_byte, local_storage_callerThread_x_uint32T_value_length_page_byte) == 0) continue;
        internal_storage_callerThread_x_void_function_x_writeInteger_x(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte + local_storage_callerThread_x_uint32T_value_offset_position_byte, local_storage_callerThread_x_uint32T_value_offset_offset_byte / local_storage_callerThread_x_uint32T_value_length_page_byte);
        memmove(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte + local_storage_callerThread_x_uint32T_value_offset_position_byte + 4, local_storage_callerThread_borrowed_unsignedChar_ptrConst_input_image_byte + local_storage_callerThread_x_uint32T_value_offset_offset_byte, local_storage_callerThread_x_uint32T_value_length_page_byte);
        local_storage_callerThread_x_uint32T_value_offset_position_byte += local_storage_callerThread_x_uint32T_value_length_page_byte + 4;
        ++local_storage_callerThread_x_uint32T_value_count_changedPage_element;
    }
    internal_storage_callerThread_x_void_function_x_writeInteger_x(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte + 20, local_storage_callerThread_x_uint32T_value_count_changedPage_element);
    internal_storage_callerThread_x_void_function_x_writeInteger_x(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte + local_storage_callerThread_x_uint32T_value_offset_position_byte, internal_storage_callerThread_x_uint32T_function_result_calculateChecksum_x(local_storage_callerThread_borrowed_unsignedChar_ptr_output_packet_byte, local_storage_callerThread_x_uint32T_value_offset_position_byte));
    return local_storage_callerThread_x_uint32T_value_offset_position_byte + 4;
}
