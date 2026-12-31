#include "draw.h"
#include <stdlib.h>
#include <string.h>
extern unsigned char *encoding_encode_symbol_bor_byte(unsigned, unsigned);
extern unsigned char *encoding_get_inputBuffer_bor_byte(void);
bool encoding_encode_matrixCode(unsigned char *bor_destinationBuffer_byte, const char *bor_codeText_byte,
                                bool hasEnhancedCorrection, unsigned markerMode) {
    size_t length_byte = strlen(bor_codeText_byte);
    if (length_byte > job_maximumCodeLength_byte)
        return false;
    memcpy(encoding_get_inputBuffer_bor_byte(), bor_codeText_byte, length_byte);
    const unsigned char *bor_encodedBuffer_byte =
        encoding_encode_symbol_bor_byte((unsigned)length_byte, hasEnhancedCorrection + 2u * markerMode);
    if (bor_encodedBuffer_byte)
        memcpy(bor_destinationBuffer_byte, bor_encodedBuffer_byte, job_maximumCodeLength_byte);
    return bor_encodedBuffer_byte != NULL;
}
