#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Wasm32: each input cell is a borrowed UTF-8 pointer, byte length and kind
   (0 text, 1 number, 2 null, 3 undefined). Values need no terminator.
   One synchronous export per instance. Read output before the next encode,
   then release on both success and failure. No partial output is published. */
struct tag_serialization_any_x_recCell_val_type_cell_x {
    const char *fld_serialization_call_bor_char_ptrC_in_text_byte;
    uint32_t fld_serialization_call_x_u32_val_len_length_byte;
    uint32_t fld_serialization_call_x_u32_val_in_kind_x;
};
struct tag_serialization_any_x_recWriter_val_type_writer_x {
    char *fld_serialization_call_own_char_ptr_out_byteBuffer_byte;
    uint32_t fld_serialization_call_x_u32_val_len_used_byte, fld_serialization_call_x_u32_val_cap_buffer_byte;
    uint32_t fld_serialization_call_own_u32_arr11_stat_columnWidth_elem[11], fld_serialization_call_x_u32_val_cnt_row_elem;
    int fld_serialization_call_x_int_val_flag_isCommaSeparatedValue_x, fld_serialization_call_x_int_val_flag_isFailed_x;
};
static struct tag_serialization_any_x_recWriter_val_type_writer_x int_serialization_call_x_recWriter_val_stat_output_x;

static void int_serialization_call_append_byte_x_x_void_x(
    struct tag_serialization_any_x_recWriter_val_type_writer_x *prm_serialization_call_bor_recWriter_ptr_io_writer_x,
    const char *prm_serialization_call_bor_char_ptrC_in_text_byte, uint32_t prm_serialization_call_x_u32_val_len_text_byte) {
    if (!prm_serialization_call_x_u32_val_len_text_byte || prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_int_val_flag_isFailed_x) return;
    uint32_t loc_serialization_call_x_u32_val_len_used_byte = prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_len_used_byte;
    if (prm_serialization_call_x_u32_val_len_text_byte > prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_cap_buffer_byte - loc_serialization_call_x_u32_val_len_used_byte) {
        uint64_t loc_serialization_call_x_u64_val_cap_buffer_byte = (uint64_t)loc_serialization_call_x_u32_val_len_used_byte + prm_serialization_call_x_u32_val_len_text_byte;
        if (loc_serialization_call_x_u64_val_cap_buffer_byte <= UINT32_MAX/2) loc_serialization_call_x_u64_val_cap_buffer_byte = 2*loc_serialization_call_x_u64_val_cap_buffer_byte + 1;
        char *loc_serialization_call_own_char_ptr_stat_buffer_byte = loc_serialization_call_x_u64_val_cap_buffer_byte > UINT32_MAX ? NULL :
            realloc(prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_own_char_ptr_out_byteBuffer_byte, (size_t)loc_serialization_call_x_u64_val_cap_buffer_byte);
        if (!loc_serialization_call_own_char_ptr_stat_buffer_byte) {
            prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_int_val_flag_isFailed_x = 1;
            return;
        }
        prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_own_char_ptr_out_byteBuffer_byte = loc_serialization_call_own_char_ptr_stat_buffer_byte;
        prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_cap_buffer_byte = (uint32_t)loc_serialization_call_x_u64_val_cap_buffer_byte;
    }
    memcpy(prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_own_char_ptr_out_byteBuffer_byte + loc_serialization_call_x_u32_val_len_used_byte, prm_serialization_call_bor_char_ptrC_in_text_byte, prm_serialization_call_x_u32_val_len_text_byte);
    prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_len_used_byte += prm_serialization_call_x_u32_val_len_text_byte;
}

static struct tag_serialization_any_x_recCell_val_type_cell_x int_serialization_call_create_textCell_x_x_recCell_x(const char *prm_serialization_call_bor_char_ptrC_in_text_byte) {
    return (struct tag_serialization_any_x_recCell_val_type_cell_x){prm_serialization_call_bor_char_ptrC_in_text_byte,(uint32_t)strlen(prm_serialization_call_bor_char_ptrC_in_text_byte),0};
}
static void int_serialization_call_write_text_x_x_void_x(struct tag_serialization_any_x_recWriter_val_type_writer_x *prm_serialization_call_bor_recWriter_ptr_io_writer_x,
    const char *prm_serialization_call_bor_char_ptrC_in_text_byte) {
    int_serialization_call_append_byte_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_bor_char_ptrC_in_text_byte,(uint32_t)strlen(prm_serialization_call_bor_char_ptrC_in_text_byte));
}

static struct tag_serialization_any_x_recCell_val_type_cell_x int_serialization_call_encode_number_x_x_recCell_x(
    char *prm_serialization_call_bor_char_ptr_out_destination_byte, uint32_t prm_serialization_call_x_u32_val_in_number_x) {
    uint32_t loc_serialization_call_x_u32_val_len_used_byte = 10;
    do {
        prm_serialization_call_bor_char_ptr_out_destination_byte[--loc_serialization_call_x_u32_val_len_used_byte] = (char)('0' + prm_serialization_call_x_u32_val_in_number_x%10);
    } while ((prm_serialization_call_x_u32_val_in_number_x /= 10));
    return (struct tag_serialization_any_x_recCell_val_type_cell_x){prm_serialization_call_bor_char_ptr_out_destination_byte + loc_serialization_call_x_u32_val_len_used_byte,10-loc_serialization_call_x_u32_val_len_used_byte,1};
}
static void int_serialization_call_write_number_x_x_void_x(
    struct tag_serialization_any_x_recWriter_val_type_writer_x *prm_serialization_call_bor_recWriter_ptr_io_writer_x, uint32_t prm_serialization_call_x_u32_val_in_number_x) {
    char loc_serialization_call_own_char_arr10_out_decimal_byte[10];
    struct tag_serialization_any_x_recCell_val_type_cell_x loc_serialization_call_x_recCell_val_stat_part_x = int_serialization_call_encode_number_x_x_recCell_x(loc_serialization_call_own_char_arr10_out_decimal_byte,prm_serialization_call_x_u32_val_in_number_x);
    int_serialization_call_append_byte_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,loc_serialization_call_x_recCell_val_stat_part_x.fld_serialization_call_bor_char_ptrC_in_text_byte,loc_serialization_call_x_recCell_val_stat_part_x.fld_serialization_call_x_u32_val_len_length_byte);
}

/* Match the existing UTF-16 width calculation: astral codepoints occupy
   two wide units. Width includes control characters removed from XML. */
static void int_serialization_call_escape_text_x_x_void_x(
    struct tag_serialization_any_x_recWriter_val_type_writer_x *prm_serialization_call_bor_recWriter_ptr_io_writer_x,
    struct tag_serialization_any_x_recCell_val_type_cell_x prm_serialization_call_x_recCell_val_in_value_x, uint32_t *prm_serialization_call_bor_u32_ptr_io_width_elem) {
    uint32_t loc_serialization_call_x_u32_val_len_used_byte = 0;
    for (uint32_t loc_serialization_call_x_u32_val_idx_character_elem = 0; loc_serialization_call_x_u32_val_idx_character_elem < prm_serialization_call_x_recCell_val_in_value_x.fld_serialization_call_x_u32_val_len_length_byte; ++loc_serialization_call_x_u32_val_idx_character_elem) {
        unsigned char loc_serialization_call_x_uChr_val_stat_character_byte = (unsigned char)prm_serialization_call_x_recCell_val_in_value_x.fld_serialization_call_bor_char_ptrC_in_text_byte[loc_serialization_call_x_u32_val_idx_character_elem];
        const char *loc_serialization_call_bor_char_ptrC_stat_replacement_byte = NULL;
        if (prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_int_val_flag_isCommaSeparatedValue_x) {
            if (loc_serialization_call_x_uChr_val_stat_character_byte == '"') loc_serialization_call_bor_char_ptrC_stat_replacement_byte = "\"\"";
        } else {
            if (*prm_serialization_call_bor_u32_ptr_io_width_elem < 55) {
                if (loc_serialization_call_x_uChr_val_stat_character_byte < 128 || loc_serialization_call_x_uChr_val_stat_character_byte == 194 || loc_serialization_call_x_uChr_val_stat_character_byte == 195) ++*prm_serialization_call_bor_u32_ptr_io_width_elem;
                else if (loc_serialization_call_x_uChr_val_stat_character_byte >= 196) *prm_serialization_call_bor_u32_ptr_io_width_elem += loc_serialization_call_x_uChr_val_stat_character_byte >= 240 ? 4 : 2;
            }
            switch (loc_serialization_call_x_uChr_val_stat_character_byte) {
            case '&': loc_serialization_call_bor_char_ptrC_stat_replacement_byte = "&amp;"; break;
            case '<': loc_serialization_call_bor_char_ptrC_stat_replacement_byte = "&lt;"; break;
            case '>': loc_serialization_call_bor_char_ptrC_stat_replacement_byte = "&gt;"; break;
            case '"': loc_serialization_call_bor_char_ptrC_stat_replacement_byte = "&quot;"; break;
            case '\'': loc_serialization_call_bor_char_ptrC_stat_replacement_byte = "&#39;"; break;
            default:
                if (loc_serialization_call_x_uChr_val_stat_character_byte < 32 && loc_serialization_call_x_uChr_val_stat_character_byte != 9 && loc_serialization_call_x_uChr_val_stat_character_byte != 10 && loc_serialization_call_x_uChr_val_stat_character_byte != 13) loc_serialization_call_bor_char_ptrC_stat_replacement_byte = "";
            }
        }
        if (loc_serialization_call_bor_char_ptrC_stat_replacement_byte) {
            int_serialization_call_append_byte_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_x_recCell_val_in_value_x.fld_serialization_call_bor_char_ptrC_in_text_byte+loc_serialization_call_x_u32_val_len_used_byte,loc_serialization_call_x_u32_val_idx_character_elem-loc_serialization_call_x_u32_val_len_used_byte);
            int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,loc_serialization_call_bor_char_ptrC_stat_replacement_byte);
            loc_serialization_call_x_u32_val_len_used_byte = loc_serialization_call_x_u32_val_idx_character_elem + 1;
        }
    }
    if (loc_serialization_call_x_u32_val_len_used_byte < prm_serialization_call_x_recCell_val_in_value_x.fld_serialization_call_x_u32_val_len_length_byte)
        int_serialization_call_append_byte_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_x_recCell_val_in_value_x.fld_serialization_call_bor_char_ptrC_in_text_byte+loc_serialization_call_x_u32_val_len_used_byte,prm_serialization_call_x_recCell_val_in_value_x.fld_serialization_call_x_u32_val_len_length_byte-loc_serialization_call_x_u32_val_len_used_byte);
}

static void int_serialization_call_write_cell_x_x_void_x(
    struct tag_serialization_any_x_recWriter_val_type_writer_x *prm_serialization_call_bor_recWriter_ptr_io_writer_x,
    uint32_t prm_serialization_call_x_u32_val_idx_column_elem, const struct tag_serialization_any_x_recCell_val_type_cell_x *prm_serialization_call_bor_recCell_ptrC_in_value_x,
    uint32_t prm_serialization_call_x_u32_val_cnt_field_elem, struct tag_serialization_any_x_recCell_val_type_cell_x prm_serialization_call_x_recCell_val_in_row_x) {
    int loc_serialization_call_x_int_val_flag_isNumeric_x = prm_serialization_call_x_u32_val_cnt_field_elem == 1 && prm_serialization_call_bor_recCell_ptrC_in_value_x[0].fld_serialization_call_x_u32_val_in_kind_x == 1;
    uint32_t loc_serialization_call_x_u32_val_len_column_elem = 0;
    if (prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_int_val_flag_isCommaSeparatedValue_x) {
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_x_u32_val_idx_column_elem ? ",\"" : "\"");
        for (uint32_t loc_serialization_call_x_u32_val_idx_field_elem=0; loc_serialization_call_x_u32_val_idx_field_elem<prm_serialization_call_x_u32_val_cnt_field_elem; ++loc_serialization_call_x_u32_val_idx_field_elem) {
            if (!prm_serialization_call_bor_recCell_ptrC_in_value_x[loc_serialization_call_x_u32_val_idx_field_elem].fld_serialization_call_x_u32_val_len_length_byte) continue;
            char loc_serialization_call_x_char_val_stat_column_byte = prm_serialization_call_bor_recCell_ptrC_in_value_x[loc_serialization_call_x_u32_val_idx_field_elem].fld_serialization_call_bor_char_ptrC_in_text_byte[0];
            if (loc_serialization_call_x_char_val_stat_column_byte && strchr("=+-@\t\r",loc_serialization_call_x_char_val_stat_column_byte)) int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,"'");
            break;
        }
    } else {
        char loc_serialization_call_x_char_val_stat_column_byte = (char)('A'+prm_serialization_call_x_u32_val_idx_column_elem);
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,"<c r=\"");
        int_serialization_call_append_byte_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,&loc_serialization_call_x_char_val_stat_column_byte,1);
        int_serialization_call_append_byte_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_x_recCell_val_in_row_x.fld_serialization_call_bor_char_ptrC_in_text_byte,prm_serialization_call_x_recCell_val_in_row_x.fld_serialization_call_x_u32_val_len_length_byte);
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_cnt_row_elem ? "\" s=\"0\" " : "\" s=\"1\" ");
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,loc_serialization_call_x_int_val_flag_isNumeric_x ? "><v>" : "t=\"inlineStr\"><is><t xml:space=\"preserve\">");
        if (prm_serialization_call_x_u32_val_cnt_field_elem == 1 && prm_serialization_call_bor_recCell_ptrC_in_value_x[0].fld_serialization_call_x_u32_val_in_kind_x >= 2) loc_serialization_call_x_u32_val_len_column_elem = prm_serialization_call_bor_recCell_ptrC_in_value_x[0].fld_serialization_call_x_u32_val_in_kind_x == 2 ? 4 : 9;
    }
    for (uint32_t loc_serialization_call_x_u32_val_idx_field_elem=0; loc_serialization_call_x_u32_val_idx_field_elem<prm_serialization_call_x_u32_val_cnt_field_elem; ++loc_serialization_call_x_u32_val_idx_field_elem)
        int_serialization_call_escape_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_bor_recCell_ptrC_in_value_x[loc_serialization_call_x_u32_val_idx_field_elem],&loc_serialization_call_x_u32_val_len_column_elem);
    int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_int_val_flag_isCommaSeparatedValue_x ? "\"" : loc_serialization_call_x_int_val_flag_isNumeric_x ? "</v></c>" : "</t></is></c>");
    if (prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_cnt_row_elem < 200 && loc_serialization_call_x_u32_val_len_column_elem > prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_own_u32_arr11_stat_columnWidth_elem[prm_serialization_call_x_u32_val_idx_column_elem])
        prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_own_u32_arr11_stat_columnWidth_elem[prm_serialization_call_x_u32_val_idx_column_elem] = loc_serialization_call_x_u32_val_len_column_elem;
}

/* Input columns: cabinet number, name, slot, point, phase, device,
   type label, collector, register, warning, alarm. */
static void int_serialization_call_write_point_x_x_void_x(
    struct tag_serialization_any_x_recWriter_val_type_writer_x *prm_serialization_call_bor_recWriter_ptr_io_writer_x,
    const struct tag_serialization_any_x_recCell_val_type_cell_x *prm_serialization_call_bor_recCell_ptrC_in_field_x, struct tag_serialization_any_x_recCell_val_type_cell_x prm_serialization_call_x_recCell_val_in_row_x) {
    char loc_serialization_call_own_char_arr10_out_decimal_byte[10];
    struct tag_serialization_any_x_recCell_val_type_cell_x loc_serialization_call_x_recCell_val_stat_part_x = int_serialization_call_encode_number_x_x_recCell_x(loc_serialization_call_own_char_arr10_out_decimal_byte,prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_cnt_row_elem);
    struct tag_serialization_any_x_recCell_val_type_cell_x loc_serialization_call_x_recCell_val_in_empty_x = int_serialization_call_create_textCell_x_x_recCell_x("");
    int_serialization_call_write_cell_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,0,&loc_serialization_call_x_recCell_val_stat_part_x,1,prm_serialization_call_x_recCell_val_in_row_x);
    int loc_serialization_call_x_int_val_flag_isSpace_x = prm_serialization_call_bor_recCell_ptrC_in_field_x[0].fld_serialization_call_x_u32_val_len_length_byte && prm_serialization_call_bor_recCell_ptrC_in_field_x[1].fld_serialization_call_x_u32_val_len_length_byte;
    struct tag_serialization_any_x_recCell_val_type_cell_x loc_serialization_call_own_recCell_arr4_stat_part_x[4] = {prm_serialization_call_bor_recCell_ptrC_in_field_x[0],int_serialization_call_create_textCell_x_x_recCell_x(loc_serialization_call_x_int_val_flag_isSpace_x ? " " : ""),prm_serialization_call_bor_recCell_ptrC_in_field_x[1]};
    int_serialization_call_write_cell_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,1,loc_serialization_call_own_recCell_arr4_stat_part_x,3,prm_serialization_call_x_recCell_val_in_row_x);
    int_serialization_call_write_cell_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,2,prm_serialization_call_bor_recCell_ptrC_in_field_x+2,1,prm_serialization_call_x_recCell_val_in_row_x);
    int_serialization_call_write_cell_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,3,prm_serialization_call_bor_recCell_ptrC_in_field_x+3,1,prm_serialization_call_x_recCell_val_in_row_x);
    loc_serialization_call_own_recCell_arr4_stat_part_x[0] = prm_serialization_call_bor_recCell_ptrC_in_field_x[4];
    int loc_serialization_call_x_int_val_flag_isPhase_x = loc_serialization_call_own_recCell_arr4_stat_part_x[0].fld_serialization_call_x_u32_val_len_length_byte == 1 && loc_serialization_call_own_recCell_arr4_stat_part_x[0].fld_serialization_call_bor_char_ptrC_in_text_byte[0] >= 'A' && loc_serialization_call_own_recCell_arr4_stat_part_x[0].fld_serialization_call_bor_char_ptrC_in_text_byte[0] <= 'C';
    loc_serialization_call_own_recCell_arr4_stat_part_x[1] = int_serialization_call_create_textCell_x_x_recCell_x("相");
    int_serialization_call_write_cell_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,4,loc_serialization_call_own_recCell_arr4_stat_part_x,loc_serialization_call_x_int_val_flag_isPhase_x ? 2 : 1,prm_serialization_call_x_recCell_val_in_row_x);
    for (uint32_t loc_serialization_call_x_u32_val_idx_column_elem=5; loc_serialization_call_x_u32_val_idx_column_elem<=8; ++loc_serialization_call_x_u32_val_idx_column_elem)
        int_serialization_call_write_cell_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,loc_serialization_call_x_u32_val_idx_column_elem,loc_serialization_call_x_u32_val_idx_column_elem == 7 && prm_serialization_call_bor_recCell_ptrC_in_field_x[loc_serialization_call_x_u32_val_idx_column_elem].fld_serialization_call_x_u32_val_in_kind_x >= 2 ? &loc_serialization_call_x_recCell_val_in_empty_x : prm_serialization_call_bor_recCell_ptrC_in_field_x+loc_serialization_call_x_u32_val_idx_column_elem,1,prm_serialization_call_x_recCell_val_in_row_x);
    int loc_serialization_call_x_int_val_flag_isLimitList_x = prm_serialization_call_bor_recCell_ptrC_in_field_x[9].fld_serialization_call_x_u32_val_in_kind_x < 2 || prm_serialization_call_bor_recCell_ptrC_in_field_x[10].fld_serialization_call_x_u32_val_in_kind_x < 2;
    loc_serialization_call_own_recCell_arr4_stat_part_x[0] = prm_serialization_call_bor_recCell_ptrC_in_field_x[9];
    loc_serialization_call_own_recCell_arr4_stat_part_x[1] = int_serialization_call_create_textCell_x_x_recCell_x("/");
    loc_serialization_call_own_recCell_arr4_stat_part_x[2] = prm_serialization_call_bor_recCell_ptrC_in_field_x[10];
    loc_serialization_call_own_recCell_arr4_stat_part_x[3] = int_serialization_call_create_textCell_x_x_recCell_x("℃");
    int_serialization_call_write_cell_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,9,loc_serialization_call_own_recCell_arr4_stat_part_x,loc_serialization_call_x_int_val_flag_isLimitList_x ? 4 : 0,prm_serialization_call_x_recCell_val_in_row_x);
}

static void int_serialization_call_write_row_x_x_void_x(
    struct tag_serialization_any_x_recWriter_val_type_writer_x *prm_serialization_call_bor_recWriter_ptr_io_writer_x, uint32_t prm_serialization_call_x_u32_val_idx_sheet_elem,
    const struct tag_serialization_any_x_recCell_val_type_cell_x *prm_serialization_call_bor_recCell_ptrC_in_field_x, uint32_t prm_serialization_call_x_u32_val_cnt_column_elem) {
    char loc_serialization_call_own_char_arr10_out_rowNumber_byte[10];
    struct tag_serialization_any_x_recCell_val_type_cell_x loc_serialization_call_x_recCell_val_in_row_x = int_serialization_call_encode_number_x_x_recCell_x(loc_serialization_call_own_char_arr10_out_rowNumber_byte,prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_cnt_row_elem+1);
    if (!prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_int_val_flag_isCommaSeparatedValue_x) {
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,"<row r=\"");
        int_serialization_call_append_byte_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,loc_serialization_call_x_recCell_val_in_row_x.fld_serialization_call_bor_char_ptrC_in_text_byte,loc_serialization_call_x_recCell_val_in_row_x.fld_serialization_call_x_u32_val_len_length_byte);
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_cnt_row_elem ? "\" ht=\"21\" customHeight=\"1\">" : "\" ht=\"29\" customHeight=\"1\">");
    }
    if (!prm_serialization_call_x_u32_val_idx_sheet_elem && prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_cnt_row_elem)
        int_serialization_call_write_point_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_bor_recCell_ptrC_in_field_x,loc_serialization_call_x_recCell_val_in_row_x);
    else for (uint32_t loc_serialization_call_x_u32_val_idx_column_elem=0; loc_serialization_call_x_u32_val_idx_column_elem<prm_serialization_call_x_u32_val_cnt_column_elem; ++loc_serialization_call_x_u32_val_idx_column_elem)
        int_serialization_call_write_cell_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,loc_serialization_call_x_u32_val_idx_column_elem,prm_serialization_call_bor_recCell_ptrC_in_field_x+loc_serialization_call_x_u32_val_idx_column_elem,1,loc_serialization_call_x_recCell_val_in_row_x);
    int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_int_val_flag_isCommaSeparatedValue_x ? "\r\n" : "</row>");
    ++prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_x_u32_val_cnt_row_elem;
}

static void int_serialization_call_write_header_x_x_void_x(
    struct tag_serialization_any_x_recWriter_val_type_writer_x *prm_serialization_call_bor_recWriter_ptr_io_writer_x, uint32_t prm_serialization_call_x_u32_val_cnt_column_elem) {
    int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
        "<worksheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">"
        "<sheetViews><sheetView workbookViewId=\"0\"><pane ySplit=\"1\" topLeftCell=\"A2\" "
        "activePane=\"bottomLeft\" state=\"frozen\"/></sheetView></sheetViews><cols>");
    for (uint32_t loc_serialization_call_x_u32_val_idx_column_elem=0; loc_serialization_call_x_u32_val_idx_column_elem<prm_serialization_call_x_u32_val_cnt_column_elem; ++loc_serialization_call_x_u32_val_idx_column_elem) {
        uint32_t loc_serialization_call_x_u32_val_len_column_elem = prm_serialization_call_bor_recWriter_ptr_io_writer_x->fld_serialization_call_own_u32_arr11_stat_columnWidth_elem[loc_serialization_call_x_u32_val_idx_column_elem]+5;
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,"<col min=\"");
        int_serialization_call_write_number_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,loc_serialization_call_x_u32_val_idx_column_elem+1);
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,"\" max=\"");
        int_serialization_call_write_number_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,loc_serialization_call_x_u32_val_idx_column_elem+1);
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,"\" width=\"");
        int_serialization_call_write_number_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,loc_serialization_call_x_u32_val_len_column_elem < 8 ? 8 : loc_serialization_call_x_u32_val_len_column_elem > 60 ? 60 : loc_serialization_call_x_u32_val_len_column_elem);
        int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,"\" customWidth=\"1\"/>");
    }
    int_serialization_call_write_text_x_x_void_x(prm_serialization_call_bor_recWriter_ptr_io_writer_x,"</cols><sheetData>");
}

int external_serialization_callerThread_x_int_function_result_includePoint_x(int prm_serialization_call_x_int_val_flag_hasNote_x, int prm_serialization_call_x_int_val_flag_isTray_x) {
    return prm_serialization_call_x_int_val_flag_hasNote_x || !prm_serialization_call_x_int_val_flag_isTray_x;
}

/* sheet 0 points, 1 cabinets, 2 log. Header is appended last so column
   widths can be measured during encoding; host joins the two UTF-8 spans.
   Returns start of header, or UINT32_MAX on allocation failure. */
uint32_t external_serialization_callerThread_x_uint32T_function_offset_encodeSheet_byte(
    uint32_t prm_serialization_call_x_u32_val_idx_sheet_elem, uint32_t prm_serialization_call_x_u32_val_idx_format_elem,
    const struct tag_serialization_any_x_recCell_val_type_cell_x *prm_serialization_call_bor_recCell_ptrC_in_field_x, uint32_t prm_serialization_call_x_u32_val_cnt_inputCell_elem) {
    static const char *loc_serialization_call_bor_char_arr3Arr11PtrC_in_heading_byte[3][11] = {
        {"序","柜号/柜名","槽位","监测点位","相别","传感器 ID","设备类型","绑定采集器","寄存器","预警/报警"},
        {"项目","配电室","电压等级","柜号","柜名","柜型","采集器 ID","通信地址","首寄存器","模板","已装柜"},
        {"调试人","时间","项目","配电室","柜号","记录","槽位","核验方式","备注","原始码"}
    };
    if (prm_serialization_call_x_u32_val_idx_sheet_elem >= 3) return UINT32_MAX;
    struct tag_serialization_any_x_recWriter_val_type_writer_x *loc_serialization_call_bor_recWriter_ptr_stat_writer_x = &int_serialization_call_x_recWriter_val_stat_output_x;
    loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_u32_val_len_used_byte = 0;
    loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_u32_val_cnt_row_elem = 0;
    loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_int_val_flag_isCommaSeparatedValue_x = prm_serialization_call_x_u32_val_idx_format_elem == 1;
    memset(loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_own_u32_arr11_stat_columnWidth_elem,0,sizeof loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_own_u32_arr11_stat_columnWidth_elem);
    if (loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_int_val_flag_isCommaSeparatedValue_x) int_serialization_call_write_text_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,"\xef\xbb\xbf");
    uint32_t loc_serialization_call_x_u32_val_cnt_column_elem = prm_serialization_call_x_u32_val_idx_sheet_elem == 1 ? 11 : 10;
    uint32_t loc_serialization_call_x_u32_val_len_record_elem = prm_serialization_call_x_u32_val_idx_sheet_elem == 2 ? 10 : 11;
    if (prm_serialization_call_x_u32_val_cnt_inputCell_elem % loc_serialization_call_x_u32_val_len_record_elem) return UINT32_MAX;
    prm_serialization_call_x_u32_val_cnt_inputCell_elem /= loc_serialization_call_x_u32_val_len_record_elem;
    struct tag_serialization_any_x_recCell_val_type_cell_x loc_serialization_call_own_recCell_arr11_stat_cell_x[11];
    for (uint32_t loc_serialization_call_x_u32_val_idx_column_elem=0; loc_serialization_call_x_u32_val_idx_column_elem<loc_serialization_call_x_u32_val_cnt_column_elem; ++loc_serialization_call_x_u32_val_idx_column_elem)
        loc_serialization_call_own_recCell_arr11_stat_cell_x[loc_serialization_call_x_u32_val_idx_column_elem] = int_serialization_call_create_textCell_x_x_recCell_x(loc_serialization_call_bor_char_arr3Arr11PtrC_in_heading_byte[prm_serialization_call_x_u32_val_idx_sheet_elem][loc_serialization_call_x_u32_val_idx_column_elem]);
    int_serialization_call_write_row_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,prm_serialization_call_x_u32_val_idx_sheet_elem,loc_serialization_call_own_recCell_arr11_stat_cell_x,loc_serialization_call_x_u32_val_cnt_column_elem);
    for (uint32_t loc_serialization_call_x_u32_val_idx_row_elem=0; loc_serialization_call_x_u32_val_idx_row_elem<prm_serialization_call_x_u32_val_cnt_inputCell_elem; ++loc_serialization_call_x_u32_val_idx_row_elem) {
        int_serialization_call_write_row_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,prm_serialization_call_x_u32_val_idx_sheet_elem,prm_serialization_call_bor_recCell_ptrC_in_field_x,loc_serialization_call_x_u32_val_cnt_column_elem);
        prm_serialization_call_bor_recCell_ptrC_in_field_x += loc_serialization_call_x_u32_val_len_record_elem;
    }
    uint32_t loc_serialization_call_x_u32_val_len_used_byte = 0;
    if (!loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_int_val_flag_isCommaSeparatedValue_x) {
        int_serialization_call_write_text_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,"</sheetData><autoFilter ref=\"A1:");
        char loc_serialization_call_x_char_val_stat_column_byte = (char)('A'+loc_serialization_call_x_u32_val_cnt_column_elem-1);
        int_serialization_call_append_byte_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,&loc_serialization_call_x_char_val_stat_column_byte,1);
        int_serialization_call_write_number_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_u32_val_cnt_row_elem);
        int_serialization_call_write_text_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,"\"/></worksheet>");
        loc_serialization_call_x_u32_val_len_used_byte = loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_u32_val_len_used_byte;
        int_serialization_call_write_header_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,loc_serialization_call_x_u32_val_cnt_column_elem);
    }
    return loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_int_val_flag_isFailed_x ? UINT32_MAX : loc_serialization_call_x_u32_val_len_used_byte;
}

/* Receives three text cells: project, room, first cabinet number. */
int external_serialization_callerThread_x_int_function_result_encodeFileName_x(
    uint32_t prm_serialization_call_x_u32_val_idx_format_elem, uint32_t prm_serialization_call_x_u32_val_cnt_cabinet_elem,
    const struct tag_serialization_any_x_recCell_val_type_cell_x *prm_serialization_call_bor_recCell_ptrC_in_field_x) {
    struct tag_serialization_any_x_recWriter_val_type_writer_x *loc_serialization_call_bor_recWriter_ptr_stat_writer_x = &int_serialization_call_x_recWriter_val_stat_output_x;
    loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_u32_val_len_used_byte = 0;
    for (uint32_t loc_serialization_call_x_u32_val_idx_field_elem=0; loc_serialization_call_x_u32_val_idx_field_elem<(prm_serialization_call_x_u32_val_cnt_cabinet_elem == 1 ? 3u : 2u); ++loc_serialization_call_x_u32_val_idx_field_elem) {
        if (!prm_serialization_call_bor_recCell_ptrC_in_field_x[loc_serialization_call_x_u32_val_idx_field_elem].fld_serialization_call_x_u32_val_len_length_byte) continue;
        if (loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_u32_val_len_used_byte) int_serialization_call_write_text_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,"-");
        int_serialization_call_append_byte_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,prm_serialization_call_bor_recCell_ptrC_in_field_x[loc_serialization_call_x_u32_val_idx_field_elem].fld_serialization_call_bor_char_ptrC_in_text_byte,prm_serialization_call_bor_recCell_ptrC_in_field_x[loc_serialization_call_x_u32_val_idx_field_elem].fld_serialization_call_x_u32_val_len_length_byte);
    }
    for (uint32_t loc_serialization_call_x_u32_val_idx_character_elem=0; loc_serialization_call_x_u32_val_idx_character_elem<loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_u32_val_len_used_byte; ++loc_serialization_call_x_u32_val_idx_character_elem) {
        unsigned char loc_serialization_call_x_uChr_val_stat_character_byte = (unsigned char)loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_own_char_ptr_out_byteBuffer_byte[loc_serialization_call_x_u32_val_idx_character_elem];
        if (loc_serialization_call_x_uChr_val_stat_character_byte && strchr("\\/:*?\"<>|",loc_serialization_call_x_uChr_val_stat_character_byte)) loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_own_char_ptr_out_byteBuffer_byte[loc_serialization_call_x_u32_val_idx_character_elem] = '_';
    }
    int_serialization_call_write_text_x_x_void_x(loc_serialization_call_bor_recWriter_ptr_stat_writer_x,prm_serialization_call_x_u32_val_idx_format_elem == 1 ? "-测温点表.csv" :
        prm_serialization_call_x_u32_val_idx_format_elem == 2 ? "-测温点表.json" : "-测温点表.xlsx");
    return !loc_serialization_call_bor_recWriter_ptr_stat_writer_x->fld_serialization_call_x_int_val_flag_isFailed_x;
}

const char *external_serialization_callerThread_borrowed_char_functionPtrConst_result_acquireOutput_byte(void) {
    return int_serialization_call_x_recWriter_val_stat_output_x.fld_serialization_call_own_char_ptr_out_byteBuffer_byte;
}
uint32_t external_serialization_callerThread_x_uint32T_function_length_acquireOutput_byte(void) {
    return int_serialization_call_x_recWriter_val_stat_output_x.fld_serialization_call_x_u32_val_len_used_byte;
}
void external_serialization_callerThread_x_void_function_x_releaseWorkbook_x(void) {
    free(int_serialization_call_x_recWriter_val_stat_output_x.fld_serialization_call_own_char_ptr_out_byteBuffer_byte);
    int_serialization_call_x_recWriter_val_stat_output_x = (struct tag_serialization_any_x_recWriter_val_type_writer_x){0};
}

/* The host packages these constant OOXML parts and the three generated sheets. */
const char *external_serialization_callerThread_borrowed_char_functionPtrConst_result_acquirePlan_byte(uint32_t prm_serialization_call_x_u32_val_idx_format_elem, uint32_t prm_serialization_call_x_u32_val_cnt_cabinet_elem) {
    if (prm_serialization_call_x_u32_val_idx_format_elem == 1) return "{\"mime\":\"text/csv\",\"csv\":true}";
    if (prm_serialization_call_x_u32_val_idx_format_elem == 2) return "{\"mime\":\"application/json\",\"json\":true}";
    int_serialization_call_x_recWriter_val_stat_output_x.fld_serialization_call_x_u32_val_len_used_byte = 0;
    int_serialization_call_write_text_x_x_void_x(&int_serialization_call_x_recWriter_val_stat_output_x,"{\"mime\":\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet\",\"files\":{"
        "\"[Content_Types].xml\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><Types xmlns=\\\"http://schemas.openxmlformats.org/package/2006/content-types\\\"><Default Extension=\\\"rels\\\" ContentType=\\\"application/vnd.openxmlformats-package.relationships+xml\\\"/><Default Extension=\\\"xml\\\" ContentType=\\\"application/xml\\\"/><Override PartName=\\\"/xl/workbook.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml\\\"/><Override PartName=\\\"/xl/styles.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml\\\"/><Override PartName=\\\"/xl/worksheets/sheet1.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\\\"/><Override PartName=\\\"/xl/worksheets/sheet2.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\\\"/><Override PartName=\\\"/xl/worksheets/sheet3.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\\\"/></Types>\""
        ",\"_rels/.rels\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><Relationships xmlns=\\\"http://schemas.openxmlformats.org/package/2006/relationships\\\"><Relationship Id=\\\"rId1\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\\\" Target=\\\"xl/workbook.xml\\\"/></Relationships>\""
        ",\"xl/_rels/workbook.xml.rels\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><Relationships xmlns=\\\"http://schemas.openxmlformats.org/package/2006/relationships\\\"><Relationship Id=\\\"rId1\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\\\" Target=\\\"worksheets/sheet1.xml\\\"/><Relationship Id=\\\"rId2\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\\\" Target=\\\"worksheets/sheet2.xml\\\"/><Relationship Id=\\\"rId3\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\\\" Target=\\\"worksheets/sheet3.xml\\\"/><Relationship Id=\\\"rId4\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\\\" Target=\\\"styles.xml\\\"/></Relationships>\""
        ",\"xl/workbook.xml\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><workbook xmlns=\\\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\\\" xmlns:r=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\\\"><sheets><sheet name=\\\"");
    int_serialization_call_write_text_x_x_void_x(&int_serialization_call_x_recWriter_val_stat_output_x,prm_serialization_call_x_u32_val_cnt_cabinet_elem == 1 ? "测温点表" : "整站汇总点表");
    int_serialization_call_write_text_x_x_void_x(&int_serialization_call_x_recWriter_val_stat_output_x,"\\\" sheetId=\\\"1\\\" r:id=\\\"rId1\\\"/><sheet name=\\\"柜体与采集器通信参数表\\\" sheetId=\\\"2\\\" r:id=\\\"rId2\\\"/><sheet name=\\\"调试人员、时间与异常核验日志\\\" sheetId=\\\"3\\\" r:id=\\\"rId3\\\"/></sheets></workbook>\""
        ",\"xl/styles.xml\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><styleSheet xmlns=\\\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\\\"><fonts count=\\\"2\\\"><font><sz val=\\\"11\\\"/><name val=\\\"Microsoft YaHei\\\"/></font><font><b/><sz val=\\\"11\\\"/><color rgb=\\\"FF082242\\\"/><name val=\\\"Microsoft YaHei\\\"/></font></fonts><fills count=\\\"3\\\"><fill><patternFill patternType=\\\"none\\\"/></fill><fill><patternFill patternType=\\\"gray125\\\"/></fill><fill><patternFill patternType=\\\"solid\\\"><fgColor rgb=\\\"FF50C8FF\\\"/></patternFill></fill></fills><borders count=\\\"1\\\"><border/></borders><cellStyleXfs count=\\\"1\\\"><xf/></cellStyleXfs><cellXfs count=\\\"2\\\"><xf xfId=\\\"0\\\"/><xf xfId=\\\"0\\\" fontId=\\\"1\\\" fillId=\\\"2\\\" applyFill=\\\"1\\\" applyFont=\\\"1\\\"/></cellXfs><cellStyles count=\\\"1\\\"><cellStyle name=\\\"Normal\\\" xfId=\\\"0\\\" builtinId=\\\"0\\\"/></cellStyles></styleSheet>\""
        "},\"lock\":\"锁定点位\",\"sheets\":[\"xl/worksheets/sheet1.xml\",\"xl/worksheets/sheet2.xml\",\"xl/worksheets/sheet3.xml\"]}");
    int_serialization_call_append_byte_x_x_void_x(&int_serialization_call_x_recWriter_val_stat_output_x,"",1);
    return int_serialization_call_x_recWriter_val_stat_output_x.fld_serialization_call_x_int_val_flag_isFailed_x ? NULL : int_serialization_call_x_recWriter_val_stat_output_x.fld_serialization_call_own_char_ptr_out_byteBuffer_byte;
}
