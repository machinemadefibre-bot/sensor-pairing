#include "job.h"
#include <stdio.h>
#include <stdlib.h>

/* Cut-ready standalone labels at their native physical size, no external assets. */
bool graphics_write_vectorImage(FILE *bor_outputFile, const job_printJob *bor_job, size_t codeIndex) {
    const unsigned char *bor_moduleBuffer_byte = bor_job->own_codeArray_elem[codeIndex].own_moduleBuffer_byte;
    const char *bor_cabinetModel_byte = bor_job->own_cabinetModel_byte;
    job_labelSize labelSize = bor_cabinetModel_byte
                                  ? (job_labelSize){20, 3}
                                  : job_get_stickerSize(&bor_job->own_codeArray_elem[codeIndex],
                                                        bor_job->configuration.labelMode == job_markerMode);
    int moduleCount = bor_moduleBuffer_byte[0];
    double cutSize_mm = job_calculate_cutSize_mm(labelSize);
    double margin_mm = labelSize.margin_mm, moduleSize_mm = (double)labelSize.symbolSide_mm / moduleCount;
    fprintf(
        bor_outputFile,
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%gmm\" height=\"%gmm\" viewBox=\"0 0 %g %g\">\n",
        cutSize_mm, cutSize_mm, cutSize_mm, cutSize_mm);
    if (bor_cabinetModel_byte) {
        static const char *const bor_positionName_elem[] = {"左上 TL", "右上 TR", "右下 BR", "左下 BL"};
        fprintf(bor_outputFile,
                "<rect width=\"26\" height=\"26\" fill=\"white\" stroke=\"#999\" stroke-width=\".12\"/>\n"
                "<svg x=\"1\" width=\"24\" height=\"26\" overflow=\"hidden\">"
                "<g font-family=\"Microsoft YaHei UI,sans-serif\" text-anchor=\"middle\" font-weight=\"600\">"
                "<text x=\"12\" y=\"2.08\" font-size=\"1.90\">%s</text>"
                "<text x=\"12\" y=\"24.58\" dominant-baseline=\"central\" font-size=\"%.3f\">",
                bor_positionName_elem[codeIndex], job_calculate_captionHeight_mm(bor_cabinetModel_byte));
        for (; *bor_cabinetModel_byte; bor_cabinetModel_byte++) {
            switch (*bor_cabinetModel_byte) {
            case '&':
                fputs("&amp;", bor_outputFile);
                break;
            case '<':
                fputs("&lt;", bor_outputFile);
                break;
            case '>':
                fputs("&gt;", bor_outputFile);
                break;
            default:
                if ((unsigned char)*bor_cabinetModel_byte >= 32)
                    fputc(*bor_cabinetModel_byte, bor_outputFile);
            }
        }
        fputs("</text></g></svg>\n", bor_outputFile);
    } else
        fputs("<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n", bor_outputFile);
    fprintf(bor_outputFile, "<path transform=\"translate(%.1f %.1f) scale(%.10f)\" fill=\"black\" d=\"",
            margin_mm, margin_mm, moduleSize_mm);
    for (int rowIndex_row = 0; rowIndex_row < moduleCount; rowIndex_row++) {
        for (int columnIndex_col = 0; columnIndex_col < moduleCount;) {
            if (!job_get_module_bit(bor_moduleBuffer_byte, columnIndex_col, rowIndex_row)) {
                columnIndex_col++;
                continue;
            }
            int firstColumn_col = columnIndex_col;
            do {
                columnIndex_col++;
            } while (columnIndex_col < moduleCount &&
                     job_get_module_bit(bor_moduleBuffer_byte, columnIndex_col, rowIndex_row));
            fprintf(bor_outputFile, "M%d %dh%dv1H%dz", firstColumn_col, rowIndex_row,
                    columnIndex_col - firstColumn_col, firstColumn_col);
        }
    }
    fputs("\"/>\n</svg>\n", bor_outputFile);
    return !ferror(bor_outputFile);
}
