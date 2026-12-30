#include "draw.h"
#include <stdlib.h>
#include <string.h>
extern unsigned char *encode(unsigned,unsigned);
extern unsigned char *input(void);
bool ext_encoding_call_encode_matrixCode_x_x_bool_x(unsigned char *prm_encoding_call_bor_uChr_ptr_out_destinationBuffer_byte,
    const char *prm_encoding_call_bor_char_ptrC_in_codeText_byte,
    bool prm_encoding_call_x_bool_val_flag_hasEnhancedCorrection_x,
    bool prm_encoding_call_x_bool_val_flag_isMarker_x) {
    size_t loc_testEncoding_call_x_size_val_len_length_byte = strlen(prm_encoding_call_bor_char_ptrC_in_codeText_byte);
    if(loc_testEncoding_call_x_size_val_len_length_byte > file_job_call_x_int_val_cnst_maximumCodeLength_byte) return false;
    memcpy(input(), prm_encoding_call_bor_char_ptrC_in_codeText_byte, loc_testEncoding_call_x_size_val_len_length_byte);
    const unsigned char *loc_testEncoding_call_bor_uChr_ptrC_res_encodedBuffer_byte =
        encode((unsigned)loc_testEncoding_call_x_size_val_len_length_byte,
            prm_encoding_call_x_bool_val_flag_hasEnhancedCorrection_x + 2u * prm_encoding_call_x_bool_val_flag_isMarker_x);
    if(loc_testEncoding_call_bor_uChr_ptrC_res_encodedBuffer_byte)
        memcpy(prm_encoding_call_bor_uChr_ptr_out_destinationBuffer_byte,
            loc_testEncoding_call_bor_uChr_ptrC_res_encodedBuffer_byte,
            file_job_call_x_int_val_cnst_maximumCodeLength_byte);
    return loc_testEncoding_call_bor_uChr_ptrC_res_encodedBuffer_byte!=NULL;
}
