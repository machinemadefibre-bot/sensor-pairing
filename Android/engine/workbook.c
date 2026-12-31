#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Wasm32: each input cell is a borrowed UTF-8 pointer, byte length and kind
   (0 text, 1 number, 2 null, 3 undefined). Values need no terminator.
   One synchronous export per instance. Read output before the next encode,
   then release on both success and failure. No partial output is published. */
struct sheetCell {
    const char *bor_text_byte;
    uint32_t length_byte;
    uint32_t kind;
};
struct sheetWriter {
    char *own_buffer_byte;
    uint32_t used_byte, bufferCapacity_byte;
    uint32_t own_columnWidth_elem[11], rowCount_row;
    int isCommaSeparatedValue, isFailed;
};
static struct sheetWriter output;

static void append_byte(struct sheetWriter *bor_writer, const char *bor_text_byte, uint32_t textLength_byte) {
    if (!textLength_byte || bor_writer->isFailed)
        return;
    uint32_t used_byte = bor_writer->used_byte;
    if (textLength_byte > bor_writer->bufferCapacity_byte - used_byte) {
        uint64_t bufferCapacity_byte = (uint64_t)used_byte + textLength_byte;
        if (bufferCapacity_byte <= UINT32_MAX / 2)
            bufferCapacity_byte = 2 * bufferCapacity_byte + 1;
        char *own_buffer_byte = bufferCapacity_byte > UINT32_MAX
                                    ? NULL
                                    : realloc(bor_writer->own_buffer_byte, (size_t)bufferCapacity_byte);
        if (!own_buffer_byte) {
            bor_writer->isFailed = 1;
            return;
        }
        bor_writer->own_buffer_byte = own_buffer_byte;
        bor_writer->bufferCapacity_byte = (uint32_t)bufferCapacity_byte;
    }
    memcpy(bor_writer->own_buffer_byte + used_byte, bor_text_byte, textLength_byte);
    bor_writer->used_byte += textLength_byte;
}

static struct sheetCell create_textCell(const char *bor_text_byte) {
    return (struct sheetCell){bor_text_byte, (uint32_t)strlen(bor_text_byte), 0};
}
static void write_text(struct sheetWriter *bor_writer, const char *bor_text_byte) {
    append_byte(bor_writer, bor_text_byte, (uint32_t)strlen(bor_text_byte));
}

static struct sheetCell encode_number(char *bor_destination_byte, uint32_t number) {
    uint32_t used_byte = 10;
    do {
        bor_destination_byte[--used_byte] = (char)('0' + number % 10);
    } while ((number /= 10));
    return (struct sheetCell){bor_destination_byte + used_byte, 10 - used_byte, 1};
}
static void write_number(struct sheetWriter *bor_writer, uint32_t number) {
    char own_decimal_byte[10];
    struct sheetCell part = encode_number(own_decimal_byte, number);
    append_byte(bor_writer, part.bor_text_byte, part.length_byte);
}

/* Match the existing UTF-16 width calculation: astral codepoints occupy
   two wide units. Width includes control characters removed from XML. */
static void escape_text(struct sheetWriter *bor_writer, struct sheetCell value, uint32_t *bor_width_elem) {
    uint32_t used_byte = 0;
    for (uint32_t characterIndex_elem = 0; characterIndex_elem < value.length_byte; ++characterIndex_elem) {
        unsigned char character_byte = (unsigned char)value.bor_text_byte[characterIndex_elem];
        const char *bor_replacement_byte = NULL;
        if (bor_writer->isCommaSeparatedValue) {
            if (character_byte == '"')
                bor_replacement_byte = "\"\"";
        } else {
            if (*bor_width_elem < 55) {
                if (character_byte < 128 || character_byte == 194 || character_byte == 195)
                    ++*bor_width_elem;
                else if (character_byte >= 196)
                    *bor_width_elem += character_byte >= 240 ? 4 : 2;
            }
            switch (character_byte) {
            case '&':
                bor_replacement_byte = "&amp;";
                break;
            case '<':
                bor_replacement_byte = "&lt;";
                break;
            case '>':
                bor_replacement_byte = "&gt;";
                break;
            case '"':
                bor_replacement_byte = "&quot;";
                break;
            case '\'':
                bor_replacement_byte = "&#39;";
                break;
            default:
                if (character_byte < 32 && character_byte != 9 && character_byte != 10 &&
                    character_byte != 13)
                    bor_replacement_byte = "";
            }
        }
        if (bor_replacement_byte) {
            append_byte(bor_writer, value.bor_text_byte + used_byte, characterIndex_elem - used_byte);
            write_text(bor_writer, bor_replacement_byte);
            used_byte = characterIndex_elem + 1;
        }
    }
    if (used_byte < value.length_byte)
        append_byte(bor_writer, value.bor_text_byte + used_byte, value.length_byte - used_byte);
}

static void write_cell(struct sheetWriter *bor_writer, uint32_t columnIndex_col,
                       const struct sheetCell *bor_value, uint32_t fieldCount_elem, struct sheetCell row) {
    int isNumeric = fieldCount_elem == 1 && bor_value[0].kind == 1;
    uint32_t columnLength_col = 0;
    if (bor_writer->isCommaSeparatedValue) {
        write_text(bor_writer, columnIndex_col ? ",\"" : "\"");
        for (uint32_t fieldIndex_elem = 0; fieldIndex_elem < fieldCount_elem; ++fieldIndex_elem) {
            if (!bor_value[fieldIndex_elem].length_byte)
                continue;
            char column_byte = bor_value[fieldIndex_elem].bor_text_byte[0];
            if (column_byte && strchr("=+-@\t\r", column_byte))
                write_text(bor_writer, "'");
            break;
        }
    } else {
        char column_byte = (char)('A' + columnIndex_col);
        write_text(bor_writer, "<c r=\"");
        append_byte(bor_writer, &column_byte, 1);
        append_byte(bor_writer, row.bor_text_byte, row.length_byte);
        write_text(bor_writer, bor_writer->rowCount_row ? "\" s=\"0\" " : "\" s=\"1\" ");
        write_text(bor_writer, isNumeric ? "><v>" : "t=\"inlineStr\"><is><t xml:space=\"preserve\">");
        if (fieldCount_elem == 1 && bor_value[0].kind >= 2)
            columnLength_col = bor_value[0].kind == 2 ? 4 : 9;
    }
    for (uint32_t fieldIndex_elem = 0; fieldIndex_elem < fieldCount_elem; ++fieldIndex_elem)
        escape_text(bor_writer, bor_value[fieldIndex_elem], &columnLength_col);
    write_text(bor_writer, bor_writer->isCommaSeparatedValue ? "\""
                           : isNumeric                       ? "</v></c>"
                                                             : "</t></is></c>");
    if (bor_writer->rowCount_row < 200 &&
        columnLength_col > bor_writer->own_columnWidth_elem[columnIndex_col])
        bor_writer->own_columnWidth_elem[columnIndex_col] = columnLength_col;
}

/* Input columns: cabinet number, name, slot, point, phase, device,
   type label, collector, register, warning, alarm. */
static void write_point(struct sheetWriter *bor_writer, const struct sheetCell *bor_field,
                        struct sheetCell row) {
    char own_decimal_byte[10];
    struct sheetCell part = encode_number(own_decimal_byte, bor_writer->rowCount_row);
    struct sheetCell empty = create_textCell("");
    write_cell(bor_writer, 0, &part, 1, row);
    int isSpace = bor_field[0].length_byte && bor_field[1].length_byte;
    struct sheetCell own_part[4] = {bor_field[0], create_textCell(isSpace ? " " : ""), bor_field[1]};
    write_cell(bor_writer, 1, own_part, 3, row);
    write_cell(bor_writer, 2, bor_field + 2, 1, row);
    write_cell(bor_writer, 3, bor_field + 3, 1, row);
    own_part[0] = bor_field[4];
    int isPhase = own_part[0].length_byte == 1 && own_part[0].bor_text_byte[0] >= 'A' &&
                  own_part[0].bor_text_byte[0] <= 'C';
    own_part[1] = create_textCell("相");
    write_cell(bor_writer, 4, own_part, isPhase ? 2 : 1, row);
    for (uint32_t columnIndex_col = 5; columnIndex_col <= 8; ++columnIndex_col)
        write_cell(bor_writer, columnIndex_col,
                   columnIndex_col == 7 && bor_field[columnIndex_col].kind >= 2 ? &empty
                                                                                : bor_field + columnIndex_col,
                   1, row);
    int isLimitList = bor_field[9].kind < 2 || bor_field[10].kind < 2;
    own_part[0] = bor_field[9];
    own_part[1] = create_textCell("/");
    own_part[2] = bor_field[10];
    own_part[3] = create_textCell("℃");
    write_cell(bor_writer, 9, own_part, isLimitList ? 4 : 0, row);
}

static void write_row(struct sheetWriter *bor_writer, uint32_t sheetIndex_elem,
                      const struct sheetCell *bor_field, uint32_t columnCount_col) {
    char own_rowNumber_byte[10];
    struct sheetCell row = encode_number(own_rowNumber_byte, bor_writer->rowCount_row + 1);
    if (!bor_writer->isCommaSeparatedValue) {
        write_text(bor_writer, "<row r=\"");
        append_byte(bor_writer, row.bor_text_byte, row.length_byte);
        write_text(bor_writer, bor_writer->rowCount_row ? "\" ht=\"21\" customHeight=\"1\">"
                                                        : "\" ht=\"29\" customHeight=\"1\">");
    }
    if (!sheetIndex_elem && bor_writer->rowCount_row)
        write_point(bor_writer, bor_field, row);
    else
        for (uint32_t columnIndex_col = 0; columnIndex_col < columnCount_col; ++columnIndex_col)
            write_cell(bor_writer, columnIndex_col, bor_field + columnIndex_col, 1, row);
    write_text(bor_writer, bor_writer->isCommaSeparatedValue ? "\r\n" : "</row>");
    ++bor_writer->rowCount_row;
}

static void write_header(struct sheetWriter *bor_writer, uint32_t columnCount_col) {
    write_text(bor_writer,
               "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>"
               "<worksheet xmlns=\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\">"
               "<sheetViews><sheetView workbookViewId=\"0\"><pane ySplit=\"1\" topLeftCell=\"A2\" "
               "activePane=\"bottomLeft\" state=\"frozen\"/></sheetView></sheetViews><cols>");
    for (uint32_t columnIndex_col = 0; columnIndex_col < columnCount_col; ++columnIndex_col) {
        uint32_t columnLength_col = bor_writer->own_columnWidth_elem[columnIndex_col] + 5;
        write_text(bor_writer, "<col min=\"");
        write_number(bor_writer, columnIndex_col + 1);
        write_text(bor_writer, "\" max=\"");
        write_number(bor_writer, columnIndex_col + 1);
        write_text(bor_writer, "\" width=\"");
        write_number(bor_writer, columnLength_col < 8 ? 8 : columnLength_col > 60 ? 60 : columnLength_col);
        write_text(bor_writer, "\" customWidth=\"1\"/>");
    }
    write_text(bor_writer, "</cols><sheetData>");
}

int serialization_should_includePoint(int hasNote, int isTray) {
    return hasNote || !isTray;
}

/* sheet 0 points, 1 cabinets, 2 log. Header is appended last so column
   widths can be measured during encoding; host joins the two UTF-8 spans.
   Returns start of header, or UINT32_MAX on allocation failure. */
uint32_t serialization_encode_sheet_byte(uint32_t sheetIndex_elem, uint32_t formatIndex_elem,
                                         const struct sheetCell *bor_field, uint32_t inputCellCount_elem) {
    static const char *bor_heading_byte[3][11] = {
        {"序", "柜号/柜名", "槽位", "监测点位", "相别", "传感器 ID", "设备类型", "绑定采集器", "寄存器",
         "预警/报警"},
        {"项目", "配电室", "电压等级", "柜号", "柜名", "柜型", "采集器 ID", "通信地址", "首寄存器", "模板",
         "已装柜"},
        {"调试人", "时间", "项目", "配电室", "柜号", "记录", "槽位", "核验方式", "备注", "原始码"}};
    if (sheetIndex_elem >= 3)
        return UINT32_MAX;
    struct sheetWriter *bor_writer = &output;
    bor_writer->used_byte = 0;
    bor_writer->rowCount_row = 0;
    bor_writer->isCommaSeparatedValue = formatIndex_elem == 1;
    memset(bor_writer->own_columnWidth_elem, 0, sizeof bor_writer->own_columnWidth_elem);
    if (bor_writer->isCommaSeparatedValue)
        write_text(bor_writer, "\xef\xbb\xbf");
    uint32_t columnCount_col = sheetIndex_elem == 1 ? 11 : 10;
    uint32_t recordLength_elem = sheetIndex_elem == 2 ? 10 : 11;
    if (inputCellCount_elem % recordLength_elem)
        return UINT32_MAX;
    inputCellCount_elem /= recordLength_elem;
    struct sheetCell own_cell[11];
    for (uint32_t columnIndex_col = 0; columnIndex_col < columnCount_col; ++columnIndex_col)
        own_cell[columnIndex_col] = create_textCell(bor_heading_byte[sheetIndex_elem][columnIndex_col]);
    write_row(bor_writer, sheetIndex_elem, own_cell, columnCount_col);
    for (uint32_t rowIndex_row = 0; rowIndex_row < inputCellCount_elem; ++rowIndex_row) {
        write_row(bor_writer, sheetIndex_elem, bor_field, columnCount_col);
        bor_field += recordLength_elem;
    }
    uint32_t used_byte = 0;
    if (!bor_writer->isCommaSeparatedValue) {
        write_text(bor_writer, "</sheetData><autoFilter ref=\"A1:");
        char column_byte = (char)('A' + columnCount_col - 1);
        append_byte(bor_writer, &column_byte, 1);
        write_number(bor_writer, bor_writer->rowCount_row);
        write_text(bor_writer, "\"/></worksheet>");
        used_byte = bor_writer->used_byte;
        write_header(bor_writer, columnCount_col);
    }
    return bor_writer->isFailed ? UINT32_MAX : used_byte;
}

/* Receives three text cells: project, room, first cabinet number. */
int serialization_encode_fileName(uint32_t formatIndex_elem, uint32_t cabinetCount_elem,
                                  const struct sheetCell *bor_field) {
    struct sheetWriter *bor_writer = &output;
    bor_writer->used_byte = 0;
    for (uint32_t fieldIndex_elem = 0; fieldIndex_elem < (cabinetCount_elem == 1 ? 3u : 2u);
         ++fieldIndex_elem) {
        if (!bor_field[fieldIndex_elem].length_byte)
            continue;
        if (bor_writer->used_byte)
            write_text(bor_writer, "-");
        append_byte(bor_writer, bor_field[fieldIndex_elem].bor_text_byte,
                    bor_field[fieldIndex_elem].length_byte);
    }
    for (uint32_t characterIndex_elem = 0; characterIndex_elem < bor_writer->used_byte;
         ++characterIndex_elem) {
        unsigned char character_byte = (unsigned char)bor_writer->own_buffer_byte[characterIndex_elem];
        if (character_byte && strchr("\\/:*?\"<>|", character_byte))
            bor_writer->own_buffer_byte[characterIndex_elem] = '_';
    }
    write_text(bor_writer, formatIndex_elem == 1   ? "-测温点表.csv"
                           : formatIndex_elem == 2 ? "-测温点表.json"
                                                   : "-测温点表.xlsx");
    return !bor_writer->isFailed;
}

const char *serialization_get_output_bor_byte(void) {
    return output.own_buffer_byte;
}
uint32_t serialization_get_outputLength_byte(void) {
    return output.used_byte;
}
void serialization_release_workbook(void) {
    free(output.own_buffer_byte);
    output = (struct sheetWriter){0};
}

/* The host packages these constant OOXML parts and the three generated sheets. */
const char *serialization_get_plan_bor_byte(uint32_t formatIndex_elem, uint32_t cabinetCount_elem) {
    if (formatIndex_elem == 1)
        return "{\"mime\":\"text/csv\",\"csv\":true}";
    if (formatIndex_elem == 2)
        return "{\"mime\":\"application/json\",\"json\":true}";
    output.used_byte = 0;
    write_text(
        &output,
        "{\"mime\":\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet\",\"files\":{"
        "\"[Content_Types].xml\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><Types xmlns=\\\"http://schemas.openxmlformats.org/package/2006/content-types\\\"><Default Extension=\\\"rels\\\" ContentType=\\\"application/vnd.openxmlformats-package.relationships+xml\\\"/><Default Extension=\\\"xml\\\" ContentType=\\\"application/xml\\\"/><Override PartName=\\\"/xl/workbook.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml\\\"/><Override PartName=\\\"/xl/styles.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml\\\"/><Override PartName=\\\"/xl/worksheets/sheet1.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\\\"/><Override PartName=\\\"/xl/worksheets/sheet2.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\\\"/><Override PartName=\\\"/xl/worksheets/sheet3.xml\\\" ContentType=\\\"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml\\\"/></Types>\""
        ",\"_rels/.rels\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><Relationships xmlns=\\\"http://schemas.openxmlformats.org/package/2006/relationships\\\"><Relationship Id=\\\"rId1\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\\\" Target=\\\"xl/workbook.xml\\\"/></Relationships>\""
        ",\"xl/_rels/workbook.xml.rels\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><Relationships xmlns=\\\"http://schemas.openxmlformats.org/package/2006/relationships\\\"><Relationship Id=\\\"rId1\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\\\" Target=\\\"worksheets/sheet1.xml\\\"/><Relationship Id=\\\"rId2\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\\\" Target=\\\"worksheets/sheet2.xml\\\"/><Relationship Id=\\\"rId3\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet\\\" Target=\\\"worksheets/sheet3.xml\\\"/><Relationship Id=\\\"rId4\\\" Type=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\\\" Target=\\\"styles.xml\\\"/></Relationships>\""
        ",\"xl/workbook.xml\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><workbook xmlns=\\\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\\\" xmlns:r=\\\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\\\"><sheets><sheet name=\\\"");
    write_text(&output, cabinetCount_elem == 1 ? "测温点表" : "整站汇总点表");
    write_text(
        &output,
        "\\\" sheetId=\\\"1\\\" r:id=\\\"rId1\\\"/><sheet name=\\\"柜体与采集器通信参数表\\\" sheetId=\\\"2\\\" r:id=\\\"rId2\\\"/><sheet name=\\\"调试人员、时间与异常核验日志\\\" sheetId=\\\"3\\\" r:id=\\\"rId3\\\"/></sheets></workbook>\""
        ",\"xl/styles.xml\":\"<?xml version=\\\"1.0\\\" encoding=\\\"UTF-8\\\" standalone=\\\"yes\\\"?><styleSheet xmlns=\\\"http://schemas.openxmlformats.org/spreadsheetml/2006/main\\\"><fonts count=\\\"2\\\"><font><sz val=\\\"11\\\"/><name val=\\\"Microsoft YaHei\\\"/></font><font><b/><sz val=\\\"11\\\"/><color rgb=\\\"FF082242\\\"/><name val=\\\"Microsoft YaHei\\\"/></font></fonts><fills count=\\\"3\\\"><fill><patternFill patternType=\\\"none\\\"/></fill><fill><patternFill patternType=\\\"gray125\\\"/></fill><fill><patternFill patternType=\\\"solid\\\"><fgColor rgb=\\\"FF50C8FF\\\"/></patternFill></fill></fills><borders count=\\\"1\\\"><border/></borders><cellStyleXfs count=\\\"1\\\"><xf/></cellStyleXfs><cellXfs count=\\\"2\\\"><xf xfId=\\\"0\\\"/><xf xfId=\\\"0\\\" fontId=\\\"1\\\" fillId=\\\"2\\\" applyFill=\\\"1\\\" applyFont=\\\"1\\\"/></cellXfs><cellStyles count=\\\"1\\\"><cellStyle name=\\\"Normal\\\" xfId=\\\"0\\\" builtinId=\\\"0\\\"/></cellStyles></styleSheet>\""
        "},\"lock\":\"锁定点位\",\"sheets\":[\"xl/worksheets/sheet1.xml\",\"xl/worksheets/sheet2.xml\",\"xl/worksheets/sheet3.xml\"]}");
    append_byte(&output, "", 1);
    return output.isFailed ? NULL : output.own_buffer_byte;
}
