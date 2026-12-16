/* One private workspace per WebAssembly instance. QR Model 2 byte mode. */
#include "qrcodegen.h"
static uint8_t bytes[qrcodegen_BUFFER_LEN_MAX], qr[qrcodegen_BUFFER_LEN_MAX];
uint8_t *input(void) { return bytes; }

uint8_t *encode(unsigned length, unsigned quality) {
    if (!length || length > sizeof bytes) return 0;
    if (!qrcodegen_encodeBinary(bytes,length,qr,
            (quality&1u) ? qrcodegen_Ecc_QUARTILE : qrcodegen_Ecc_MEDIUM,
            (quality&2u) ? 3 : qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, false))
        return 0;
    return qr;
}
