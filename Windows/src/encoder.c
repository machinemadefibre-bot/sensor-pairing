/* One private workspace per WebAssembly instance. QR Model 2 byte mode. */
#include "qrcodegen.h"
static uint8_t int_encoding_call_own_u8_arr3918_buffer_inputBuffer_byte[qrcodegen_BUFFER_LEN_MAX],
    int_encoding_call_own_u8_arr3918_buffer_moduleBuffer_byte[qrcodegen_BUFFER_LEN_MAX];
uint8_t *input(void) { return int_encoding_call_own_u8_arr3918_buffer_inputBuffer_byte; }

uint8_t *encode(
    unsigned prm_encoding_call_x_uint_val_len_length_byte, unsigned prm_encoding_call_x_uint_val_in_encodingOption_x) {
    if(!prm_encoding_call_x_uint_val_len_length_byte ||
        prm_encoding_call_x_uint_val_len_length_byte > sizeof int_encoding_call_own_u8_arr3918_buffer_inputBuffer_byte)
        return 0;
    if(!qrcodegen_encodeBinary(int_encoding_call_own_u8_arr3918_buffer_inputBuffer_byte,
           prm_encoding_call_x_uint_val_len_length_byte,
           int_encoding_call_own_u8_arr3918_buffer_moduleBuffer_byte,
           (prm_encoding_call_x_uint_val_in_encodingOption_x & 4u) ? qrcodegen_Ecc_HIGH :
           (prm_encoding_call_x_uint_val_in_encodingOption_x & 1u) ? qrcodegen_Ecc_QUARTILE : qrcodegen_Ecc_MEDIUM,
           (prm_encoding_call_x_uint_val_in_encodingOption_x & 2u) ? 3 : qrcodegen_VERSION_MIN,
           (prm_encoding_call_x_uint_val_in_encodingOption_x & 4u) ? qrcodegen_VERSION_MIN : qrcodegen_VERSION_MAX,
           qrcodegen_Mask_AUTO,
           false))
        return 0;
    return int_encoding_call_own_u8_arr3918_buffer_moduleBuffer_byte;
}
