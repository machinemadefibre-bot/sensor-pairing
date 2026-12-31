/* One private workspace per WebAssembly instance. QR Model 2 byte mode. */
#include "qrcodegen.h"
static uint8_t own_inputBuffer_byte[qrcodegen_BUFFER_LEN_MAX],
    own_moduleBuffer_byte[qrcodegen_BUFFER_LEN_MAX];
uint8_t *encoding_get_inputBuffer_bor_byte(void) {
    return own_inputBuffer_byte;
}

uint8_t *encoding_encode_symbol_bor_byte(unsigned length_byte, unsigned encodingOption) {
    if (!length_byte || length_byte > sizeof own_inputBuffer_byte)
        return 0;
    if (!qrcodegen_encodeBinary(own_inputBuffer_byte, length_byte, own_moduleBuffer_byte,
                                (encodingOption & 4u)   ? qrcodegen_Ecc_HIGH
                                : (encodingOption & 1u) ? qrcodegen_Ecc_QUARTILE
                                                        : qrcodegen_Ecc_MEDIUM,
                                (encodingOption & 2u) ? 3 : qrcodegen_VERSION_MIN,
                                (encodingOption & 4u) ? qrcodegen_VERSION_MIN : qrcodegen_VERSION_MAX,
                                qrcodegen_Mask_AUTO, false))
        return 0;
    return own_moduleBuffer_byte;
}
