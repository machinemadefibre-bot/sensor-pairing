#include "draw.h"
#include <math.h>

#define paperColor RGB(255, 255, 255)
#define inkColor RGB(27, 31, 32)
static const COLORREF phaseColor_elem[] = {RGB(247, 190, 42), RGB(41, 186, 96), RGB(243, 73, 60)};
static int convert_length_px(const graphics_page *bor_page, double length_mm) {
    return (int)lround(length_mm * bor_page->scale_pxPerMm);
}
static void render_rectangle(graphics_page *bor_page, double horizontalCoordinate_mm,
                             double verticalCoordinate_mm, double width_mm, double height_mm,
                             COLORREF color) {
    if (bor_page->bor_vectorStream) {
        fprintf(bor_page->bor_vectorStream, "%.5f %.5f %.5f %.5f re f\n", horizontalCoordinate_mm,
                verticalCoordinate_mm, width_mm, height_mm);
        return;
    }
    RECT rectangle_px = {convert_length_px(bor_page, horizontalCoordinate_mm),
                         convert_length_px(bor_page, verticalCoordinate_mm),
                         convert_length_px(bor_page, horizontalCoordinate_mm + width_mm),
                         convert_length_px(bor_page, verticalCoordinate_mm + height_mm)};
    if (SetDCBrushColor(bor_page->own_deviceContext, color) == CLR_INVALID ||
        !FillRect(bor_page->own_deviceContext, &rectangle_px, (HBRUSH)GetStockObject(DC_BRUSH)))
        bor_page->hasFailed = true;
}
static HFONT create_font_give(int height_px) {
    return CreateFontW(-height_px, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH,
                       L"Microsoft YaHei UI");
}

static void render_text(graphics_page *bor_page, double horizontalCoordinate_mm, double verticalCoordinate_mm,
                        double width_mm, double height_mm, const wchar_t *bor_caption_elem, COLORREF color) {
    RECT rectangle_px = {convert_length_px(bor_page, horizontalCoordinate_mm - width_mm / 2),
                         convert_length_px(bor_page, verticalCoordinate_mm - height_mm),
                         convert_length_px(bor_page, horizontalCoordinate_mm + width_mm / 2),
                         convert_length_px(bor_page, verticalCoordinate_mm + height_mm)};
    HFONT own_font = create_font_give(convert_length_px(bor_page, height_mm));
    HGDIOBJ bor_previousObject = SelectObject(bor_page->own_deviceContext, own_font);
    SetTextColor(bor_page->own_deviceContext, color);
    if (!DrawTextW(bor_page->own_deviceContext, bor_caption_elem, -1, &rectangle_px,
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS))
        bor_page->hasFailed = true;
    SelectObject(bor_page->own_deviceContext, bor_previousObject);
    DeleteObject(own_font);
}

static void render_installationPosition(graphics_page *bor_page, const wchar_t *bor_positionName_elem,
                                        double horizontalCoordinate_mm, double verticalCoordinate_mm) {
    /* Intersect the slot caption with the gap between the corner labels.
       Retain the slot centre whenever the measured text fits on both sides. */
    double padding_mm = verticalCoordinate_mm + 5 > bor_page->verticalCenter_mm + 256 - 34 ? 35 : 0;
    double leftEdge_mm =
        fmax(horizontalCoordinate_mm - 32.5, bor_page->horizontalCenter_mm - 215 + padding_mm);
    double rightEdge_mm =
        fmin(horizontalCoordinate_mm + 32.5, bor_page->horizontalCenter_mm + 215 - padding_mm);
    double width_mm = rightEdge_mm - leftEdge_mm;
    double halfWidth_mm;
    int fontSize_px = convert_length_px(bor_page, 5);
    for (;;) {
        HFONT own_font = create_font_give(fontSize_px);
        HGDIOBJ bor_previousObject = SelectObject(bor_page->own_deviceContext, own_font);
        SIZE textExtent_px = {0};
        GetTextExtentPoint32W(bor_page->own_deviceContext, bor_positionName_elem,
                              (int)wcslen(bor_positionName_elem), &textExtent_px);
        SelectObject(bor_page->own_deviceContext, bor_previousObject);
        DeleteObject(own_font);
        halfWidth_mm = textExtent_px.cx / (2 * bor_page->scale_pxPerMm) + .5;
        if (2 * halfWidth_mm <= width_mm)
            break;
        if (fontSize_px == 1) {
            halfWidth_mm = width_mm / 2;
            break;
        }
        fontSize_px =
            (int)fmax(1., floor(fontSize_px * (width_mm - 1) * bor_page->scale_pxPerMm / textExtent_px.cx));
    }
    double height_mm = fontSize_px / bor_page->scale_pxPerMm;
    double center_mm =
        fmin(rightEdge_mm - halfWidth_mm, fmax(leftEdge_mm + halfWidth_mm, horizontalCoordinate_mm));
    render_text(bor_page, center_mm, verticalCoordinate_mm, 2 * halfWidth_mm, height_mm,
                bor_positionName_elem, paperColor);
}

static void render_matrixCode(graphics_page *bor_page, const job_matrixCode *bor_code,
                              double horizontalCoordinate_mm, double verticalCoordinate_mm, bool isAnchor,
                              bool shouldDrawSymbol, bool hasCabinetModel) {
    if (!bor_code->own_codeText_byte)
        return;
    job_labelSize labelSize =
        hasCabinetModel ? (job_labelSize){20, 3} : job_get_stickerSize(bor_code, isAnchor);
    double symbolSide_mm = labelSize.symbolSide_mm, cutSize_mm = job_calculate_cutSize_mm(labelSize);
    if (!bor_page->bor_vectorStream)
        render_rectangle(bor_page, horizontalCoordinate_mm - cutSize_mm / 2,
                         verticalCoordinate_mm - cutSize_mm / 2, cutSize_mm, cutSize_mm, paperColor);
    if (!shouldDrawSymbol)
        return;
    int moduleCount = bor_code->own_moduleBuffer_byte[0];
    double moduleSize_mm = symbolSide_mm / moduleCount;
    for (int rowIndex_row = 0; rowIndex_row < moduleCount; rowIndex_row++) {
        int columnIndex_col = 0;
        while (columnIndex_col < moduleCount) {
            if (!job_get_module_bit(bor_code->own_moduleBuffer_byte, columnIndex_col, rowIndex_row)) {
                columnIndex_col++;
                continue;
            }
            int firstColumn_col = columnIndex_col;
            do {
                columnIndex_col++;
            } while (columnIndex_col < moduleCount &&
                     job_get_module_bit(bor_code->own_moduleBuffer_byte, columnIndex_col, rowIndex_row));
            double leftEdge_mm =
                       horizontalCoordinate_mm - symbolSide_mm / 2 + firstColumn_col * moduleSize_mm,
                   topEdge_mm = verticalCoordinate_mm - symbolSide_mm / 2 + rowIndex_row * moduleSize_mm;
            if (bor_page->bor_vectorStream)
                fprintf(bor_page->bor_vectorStream, "%.5f %.5f %.5f %.5f re\n", leftEdge_mm, topEdge_mm,
                        (columnIndex_col - firstColumn_col) * moduleSize_mm, moduleSize_mm);
            else
                render_rectangle(bor_page, leftEdge_mm, topEdge_mm,
                                 (columnIndex_col - firstColumn_col) * moduleSize_mm, moduleSize_mm,
                                 RGB(0, 0, 0));
        }
    }
    if (bor_page->bor_vectorStream)
        fputs("f\n", bor_page->bor_vectorStream);
}

static void render_roundedRectangle(graphics_page *bor_page, double horizontalCoordinate_mm,
                                    double verticalCoordinate_mm, double width_mm, double height_mm,
                                    double diameter_mm, COLORREF color) {
    SetDCBrushColor(bor_page->own_deviceContext, color);
    RoundRect(bor_page->own_deviceContext,
              convert_length_px(bor_page, horizontalCoordinate_mm - width_mm / 2),
              convert_length_px(bor_page, verticalCoordinate_mm - height_mm / 2),
              convert_length_px(bor_page, horizontalCoordinate_mm + width_mm / 2),
              convert_length_px(bor_page, verticalCoordinate_mm + height_mm / 2),
              convert_length_px(bor_page, diameter_mm), convert_length_px(bor_page, diameter_mm));
}

static void render_cornerMarker(graphics_page *bor_page, const job_printJob *bor_job, int cornerIndex,
                                double horizontalCoordinate_mm, double verticalCoordinate_mm,
                                bool shouldDrawOutline) {
    static const wchar_t *const bor_positionName_elem[] = {L"左上 TL", L"右上 TR", L"右下 BR", L"左下 BL"};
    if (shouldDrawOutline) {
        int leftEdge_px = convert_length_px(bor_page, horizontalCoordinate_mm - 13),
            rightEdge_px = convert_length_px(bor_page, horizontalCoordinate_mm + 13),
            topEdge_px = convert_length_px(bor_page, verticalCoordinate_mm - 13),
            bottomEdge_px = convert_length_px(bor_page, verticalCoordinate_mm + 13);
        POINT own_outline_px[] = {{leftEdge_px, topEdge_px},
                                  {rightEdge_px, topEdge_px},
                                  {rightEdge_px, bottomEdge_px},
                                  {leftEdge_px, bottomEdge_px},
                                  {leftEdge_px, topEdge_px}};
        HGDIOBJ bor_previousObject = SelectObject(bor_page->own_deviceContext, GetStockObject(DC_PEN));
        SetDCPenColor(bor_page->own_deviceContext, RGB(154, 154, 154));
        if (!Polyline(bor_page->own_deviceContext, own_outline_px, 5))
            bor_page->hasFailed = true;
        SelectObject(bor_page->own_deviceContext, bor_previousObject);
    }
    wchar_t own_cabinetModel_elem[job_maximumCodeLength_byte + 1];
    MultiByteToWideChar(CP_UTF8, 0, bor_job->own_cabinetModel_byte, -1, own_cabinetModel_elem,
                        job_maximumCodeLength_byte + 1);
    render_text(bor_page, horizontalCoordinate_mm, verticalCoordinate_mm - 11.58, 23, 1.90,
                bor_positionName_elem[cornerIndex], inkColor);
    render_text(bor_page, horizontalCoordinate_mm, verticalCoordinate_mm + 11.58, 23,
                job_calculate_captionHeight_mm(bor_job->own_cabinetModel_byte), own_cabinetModel_elem,
                inkColor);
}

static void format_faceSlot(wchar_t *bor_slotName_elem, int sensorIndex, bool isBack) {
    if (isBack)
        swprintf(bor_slotName_elem, 4, L"F%02d", sensorIndex + 1);
    else
        swprintf(bor_slotName_elem, 4, L"%lc%d", L"ABCN"[sensorIndex % 4], 1 + sensorIndex / 4);
}

static void render_tray(graphics_page *bor_page, const job_printJob *bor_job, bool shouldPremultiplyOpacity) {
    static const wchar_t *const bor_pointName_elem[][4] = {
        {L"电缆头"},
        {L"母排"},
        {L"上触头", L"下触头"},
        {L"上触头", L"下触头", L"电缆头"},
        {L"上动触头", L"上静触头", L"下动触头", L"下静触头"},
        {L"上触头", L"下触头", L"电缆头", L"母排"},
        {L"电缆头Ⅱ"},
        {L"电缆头Ⅱ", L"电缆头Ⅲ"},
        {L"R1", L"R2", L"R3", L"R4"}};
    int templateIndex = bor_job->configuration.templateIndex;
    const int trayWidth_mm = job_get_trayWidth_mm(templateIndex);
    double horizontalCoordinate_mm = bor_page->horizontalCenter_mm - trayWidth_mm / 2,
           verticalCoordinate_mm = bor_page->verticalCenter_mm - 256;
    render_rectangle(bor_page, horizontalCoordinate_mm, verticalCoordinate_mm, trayWidth_mm, 512,
                     RGB(51, 57, 57));
    render_roundedRectangle(bor_page, horizontalCoordinate_mm + trayWidth_mm / 2, verticalCoordinate_mm + 493,
                            74, 23, 22, RGB(24, 27, 27));
    for (int cornerIndex = 0; cornerIndex < 4; cornerIndex++) {
        double horizontalCenter_mm = horizontalCoordinate_mm +
                                     ((cornerIndex == 1 || cornerIndex == 2) ? trayWidth_mm - 21 : 21),
               verticalCenter_mm = verticalCoordinate_mm + (cornerIndex >= 2 ? 491 : 21);
        render_matrixCode(bor_page, bor_job->own_codeArray_elem + cornerIndex, horizontalCenter_mm,
                          verticalCenter_mm, true, true, bor_job->own_cabinetModel_byte != NULL);
        if (bor_job->own_cabinetModel_byte)
            render_cornerMarker(bor_page, bor_job, cornerIndex, horizontalCenter_mm, verticalCenter_mm,
                                false);
    }
    if (job_is_dualFace(templateIndex)) {
        const bool isBack = templateIndex == job_backLayout;
        const int columnCount_col = isBack ? 8 : 4;
        for (int sensorIndex = 0; sensorIndex < job_templateSlotCount[templateIndex]; ++sensorIndex) {
            const int columnIndex_col = sensorIndex % columnCount_col;
            const double horizontalCenter_mm =
                isBack ? 30.5 + 57 * columnIndex_col : 59 + 114 * columnIndex_col;
            const double verticalCenter_mm = isBack ? 106 + 150 * (sensorIndex / columnCount_col)
                                                    : 85 + 114 * (sensorIndex / columnCount_col);
            const bool isNeutralColumn = !isBack && columnIndex_col == 3;
            if (isNeutralColumn) {
                if (sensorIndex < columnCount_col) {
                    render_roundedRectangle(bor_page, horizontalCenter_mm, 21, 44, 9, 2.8,
                                            RGB(255, 255, 255));
                    render_text(bor_page, horizontalCenter_mm, 21, 42, 3.8, L"N / 环境", RGB(21, 25, 26));
                }
                render_roundedRectangle(bor_page, horizontalCenter_mm, verticalCenter_mm + 55, 16, 5.8, 2,
                                        RGB(29, 37, 38));
                render_roundedRectangle(bor_page, horizontalCenter_mm - 5.2, verticalCenter_mm + 55, 1.6, 3.4,
                                        .6, RGB(255, 255, 255));
            } else if (!isBack && sensorIndex < columnCount_col) {
                wchar_t own_phaseName_elem[] = {L"ABCN"[columnIndex_col], 0};
                render_rectangle(bor_page, horizontalCenter_mm - 22, 16.5, 44, 9,
                                 phaseColor_elem[columnIndex_col]);
                render_text(bor_page, horizontalCenter_mm, 21, 20, 6, own_phaseName_elem, inkColor);
            }
            render_roundedRectangle(bor_page, horizontalCenter_mm, verticalCenter_mm, isBack ? 32 : 94,
                                    isBack ? 124 : 94, 10, RGB(24, 27, 27));
            wchar_t own_slotName_elem[4];
            format_faceSlot(own_slotName_elem, sensorIndex, isBack);
            render_text(bor_page, horizontalCenter_mm + isNeutralColumn,
                        verticalCenter_mm + (isBack ? 67 : 55), 16, isNeutralColumn ? 3 : 4.5,
                        own_slotName_elem, paperColor);
            render_matrixCode(bor_page, bor_job->own_codeArray_elem + job_firstSensorIndex_elem + sensorIndex,
                              horizontalCenter_mm, verticalCenter_mm, false, true, false);
        }
    } else {
        for (int columnIndex_col = 0; columnIndex_col < 3; columnIndex_col++) {
            double horizontalCenter_mm = horizontalCoordinate_mm + 73 + 142 * columnIndex_col;
            render_rectangle(bor_page, horizontalCenter_mm - 27, verticalCoordinate_mm + 16.5, 54, 9,
                             phaseColor_elem[columnIndex_col]);
            wchar_t own_phaseName_elem[] = {L'A' + columnIndex_col, L' ', L'相', 0};
            render_text(bor_page, horizontalCenter_mm, verticalCoordinate_mm + 21, 66, 6, own_phaseName_elem,
                        inkColor);
        }
        for (int sensorIndex = 0; sensorIndex < 12; sensorIndex++) {
            int rowIndex_row = sensorIndex / 3, columnIndex_col = sensorIndex % 3;
            double horizontalCenter_mm = horizontalCoordinate_mm + 73 + 142 * columnIndex_col,
                   verticalCenter_mm = verticalCoordinate_mm + 85 + 114 * rowIndex_row;
            render_roundedRectangle(bor_page, horizontalCenter_mm, verticalCenter_mm, 122, 94, 10,
                                    RGB(24, 27, 27));
            wchar_t own_slotCode_elem[] = {L'A' + columnIndex_col, L'1' + rowIndex_row, 0};
            render_text(bor_page, horizontalCenter_mm - 21, verticalCenter_mm, 20, 6, own_slotCode_elem,
                        phaseColor_elem[columnIndex_col]);
            bool isEnabled = sensorIndex < job_templateSlotCount[templateIndex];
            const wchar_t *bor_positionName_elem = bor_job->own_installationPosition_elem[sensorIndex];
            if (bor_positionName_elem)
                render_installationPosition(bor_page, bor_positionName_elem, horizontalCenter_mm,
                                            verticalCenter_mm + 35);
            else
                render_text(bor_page, horizontalCenter_mm, verticalCenter_mm + 35, 65, 5,
                            isEnabled ? bor_pointName_elem[templateIndex][rowIndex_row] : L"—", paperColor);
            if (!isEnabled)
                render_rectangle(bor_page, horizontalCenter_mm - 4, verticalCenter_mm, 8, 0.6,
                                 RGB(98, 101, 101));
            render_matrixCode(bor_page, bor_job->own_codeArray_elem + job_firstSensorIndex_elem + sensorIndex,
                              horizontalCenter_mm, verticalCenter_mm, false, true, false);
        }
    }
    /* GDI leaves alpha undefined. Clip to R20 with one pixel of coverage.
       PNG needs straight RGBA, WinUI premultiplied BGRA. */
    GdiFlush();
    bor_page->hasTransparency = true;
    const int radius_px = convert_length_px(bor_page, 20);
    const int leftOffset_px = (bor_page->width_px - convert_length_px(bor_page, trayWidth_mm)) / 2;
    const int topOffset_px = (bor_page->height_px - convert_length_px(bor_page, 512)) / 2;
    unsigned char *bor_pixelCursor_byte = bor_page->bor_pixelBuffer_byte;
    for (int pixelRowIndex_row = 0; pixelRowIndex_row < bor_page->height_px; pixelRowIndex_row++) {
        int verticalDistance_px =
            topOffset_px + radius_px - min(pixelRowIndex_row, bor_page->height_px - 1 - pixelRowIndex_row);
        if (verticalDistance_px <= 0) {
            for (int columnIndex_col = 0; columnIndex_col < bor_page->width_px; ++columnIndex_col)
                bor_pixelCursor_byte[4 * columnIndex_col + 3] = 255;
            bor_pixelCursor_byte += 4 * bor_page->width_px;
            continue;
        }
        for (int columnIndex_col = 0; columnIndex_col < bor_page->width_px;
             columnIndex_col++, bor_pixelCursor_byte += 4) {
            int horizontalDistance_px =
                leftOffset_px + radius_px - min(columnIndex_col, bor_page->width_px - 1 - columnIndex_col);
            int opacity = 255;
            if (horizontalDistance_px > radius_px || verticalDistance_px > radius_px)
                opacity = 0;
            else if (horizontalDistance_px > 0 && verticalDistance_px > 0) {
                double coverageRatio = radius_px + .5 -
                                       sqrt((horizontalDistance_px - .5) * (horizontalDistance_px - .5) +
                                            (verticalDistance_px - .5) * (verticalDistance_px - .5));
                opacity = (int)lround(255 * fmin(1, fmax(0, coverageRatio)));
            }
            bor_pixelCursor_byte[3] = (unsigned char)opacity;
            if (opacity < 255) {
                if (shouldPremultiplyOpacity) {
                    for (int channelIndex = 0; channelIndex < 3; channelIndex++)
                        bor_pixelCursor_byte[channelIndex] =
                            (unsigned char)((bor_pixelCursor_byte[channelIndex] * opacity + 127) / 255);
                } else if (!opacity)
                    memset(bor_pixelCursor_byte, 255, 3);
            }
        }
    }
}

/* Physical dimensions and colours from the 12P_V1 tray artwork. */
static const COLORREF stripColor_elem[] = {RGB(242, 193, 58), RGB(5, 131, 84), RGB(205, 55, 50)};
#define tagColor RGB(29, 37, 38)
static void format_slotCode(wchar_t *bor_slotName_elem, int codeIndex) {
    if (codeIndex == job_collectorIndex_elem) {
        wcscpy(bor_slotName_elem, L"GW");
        return;
    }
    int sensorIndex = codeIndex - job_firstSensorIndex_elem;
    bor_slotName_elem[0] = L'A' + sensorIndex % job_phaseCount_elem;
    bor_slotName_elem[1] = L'1' + sensorIndex / job_phaseCount_elem;
    bor_slotName_elem[2] = 0;
}
static void render_slotTag(graphics_page *bor_page, int codeIndex, double horizontalCoordinate_mm,
                           double verticalCoordinate_mm) {
    wchar_t own_slotName_elem[3];
    format_slotCode(own_slotName_elem, codeIndex);
    render_rectangle(bor_page, horizontalCoordinate_mm - 8, verticalCoordinate_mm - 2.9, 16, 5.8, tagColor);
    if (codeIndex != job_collectorIndex_elem)
        render_rectangle(bor_page, horizontalCoordinate_mm - 6, verticalCoordinate_mm - 1.7, 1.6, 3.4,
                         stripColor_elem[(codeIndex - job_firstSensorIndex_elem) % job_phaseCount_elem]);
    render_text(bor_page, horizontalCoordinate_mm + (codeIndex != job_collectorIndex_elem),
                verticalCoordinate_mm, 12, 3.7, own_slotName_elem, paperColor);
}

static void render_accessory(graphics_page *bor_page, bool isPlate) {
    for (int columnIndex_col = 0; columnIndex_col < job_phaseCount_elem; columnIndex_col++) {
        double horizontalCoordinate_mm = 42 + 63 * columnIndex_col,
               verticalCoordinate_mm = isPlate ? 201 : 72;
        wchar_t own_phaseName_elem[] = {L'A' + columnIndex_col, L' ', L'相', 0};
        render_rectangle(bor_page, horizontalCoordinate_mm - 27, verticalCoordinate_mm - 4.5, 54, 9,
                         stripColor_elem[columnIndex_col]);
        render_text(bor_page, horizontalCoordinate_mm, verticalCoordinate_mm, 50, 5.2, own_phaseName_elem,
                    columnIndex_col ? paperColor : tagColor);
    }
    for (int rowIndex_row = 0; rowIndex_row < job_trayRowCount_row; rowIndex_row++) {
        double horizontalCoordinate_mm = 78 + 18 * rowIndex_row, verticalCoordinate_mm = isPlate ? 235 : 194;
        wchar_t own_rowNumber_elem[] = {L'1' + rowIndex_row, 0};
        render_rectangle(bor_page, horizontalCoordinate_mm - 3.8, verticalCoordinate_mm - 17, 7.6, 34,
                         tagColor);
        render_text(bor_page, horizontalCoordinate_mm, verticalCoordinate_mm - 9, 7, 4.3, L"第", paperColor);
        render_text(bor_page, horizontalCoordinate_mm, verticalCoordinate_mm, 7, 5.4, own_rowNumber_elem,
                    stripColor_elem[0]);
        render_text(bor_page, horizontalCoordinate_mm, verticalCoordinate_mm + 9, 7, 4.3, L"排", paperColor);
    }
    if (!isPlate) {
        for (int codeIndex = 0; codeIndex < job_phaseCount_elem * job_trayRowCount_row; codeIndex++)
            render_slotTag(bor_page, job_firstSensorIndex_elem + codeIndex,
                           42 + 63 * (codeIndex % job_phaseCount_elem),
                           95 + 20 * (codeIndex / job_phaseCount_elem));
    }
}

static void render_deviceIdentifier(graphics_page *bor_page, const job_matrixCode *bor_code, int codeIndex,
                                    bool isPlate, int templateIndex, bool shouldPrintSlotTag,
                                    double horizontalCoordinate_mm, double verticalCoordinate_mm) {
    const char *bor_deviceIdentifier_byte = bor_code->own_codeText_byte;
    size_t length_byte = strlen(bor_deviceIdentifier_byte);
    if (!strncmp(bor_deviceIdentifier_byte, "YT|", 3)) {
        const char *bor_typeSeparator_byte = strchr(bor_deviceIdentifier_byte + 3, '|');
        if (bor_typeSeparator_byte) {
            bor_deviceIdentifier_byte = bor_typeSeparator_byte + 1;
            length_byte = strcspn(bor_deviceIdentifier_byte, "|");
        }
    }
    wchar_t own_caption_elem[job_maximumCodeLength_byte + 32];
    int prefixLength_elem;
    if (isPlate) {
        wchar_t own_slotCode_elem[4];
        if (job_is_dualFace(templateIndex))
            format_faceSlot(own_slotCode_elem, codeIndex - job_firstSensorIndex_elem,
                            templateIndex == job_backLayout);
        else
            format_slotCode(own_slotCode_elem, codeIndex);
        prefixLength_elem = swprintf(own_caption_elem, 32, L"%ls  ", own_slotCode_elem);
        if (shouldPrintSlotTag)
            render_slotTag(bor_page, codeIndex, horizontalCoordinate_mm + 26, verticalCoordinate_mm);
    } else
        prefixLength_elem = swprintf(own_caption_elem, 32, L"#%zu  ", bor_code->manifestLine_row);
    int identifierLength_elem =
        MultiByteToWideChar(CP_UTF8, 0, bor_deviceIdentifier_byte, (int)length_byte,
                            own_caption_elem + prefixLength_elem, job_maximumCodeLength_byte);
    own_caption_elem[prefixLength_elem + identifierLength_elem] = 0;
    render_text(bor_page, horizontalCoordinate_mm, verticalCoordinate_mm + 13, isPlate ? 30 : 36, 2.7,
                own_caption_elem, tagColor);
}

static void render_labelSheet(graphics_page *bor_page, const job_printJob *bor_job, size_t pageIndex_page,
                              bool shouldDrawSymbol) {
    static const wchar_t *const bor_positionName_elem[] = {L"TL  左上", L"TR  右上", L"BR  右下",
                                                           L"BL  左下"};
    bool isPlate = bor_job->configuration.labelMode == job_plateMode;
    bool hasTrayAccessory =
        !job_get_firstPrintedCodeIndex_elem(bor_job) && bor_job->configuration.labelMode != job_deviceMode;
    for (size_t codeIndex = job_get_firstPrintedCodeIndex_elem(bor_job);
         codeIndex < job_labelCountPerPage_elem &&
         pageIndex_page * job_labelCountPerPage_elem + codeIndex < bor_job->codeCount;
         codeIndex++) {
        const job_matrixCode *bor_code =
            bor_job->own_codeArray_elem + pageIndex_page * job_labelCountPerPage_elem + codeIndex;
        if (!bor_code->own_codeText_byte)
            continue;
        bool isAnchor = hasTrayAccessory && codeIndex < job_cornerCount_elem;
        job_labelCenter labelCenter =
            isAnchor  ? job_calculate_cornerCenter((int)codeIndex, isPlate)
            : isPlate ? job_calculate_plateCenter((int)codeIndex, bor_job->configuration.hasCollector)
                      : (job_labelCenter){29 + 38 * (int)(codeIndex % job_sheetColumnCount_col),
                                          27 + 39 * (int)(codeIndex / job_sheetColumnCount_col)};
        double horizontalCoordinate_mm = labelCenter.horizontalCenter_mm,
               verticalCoordinate_mm = labelCenter.verticalCenter_mm,
               halfCutSize_mm = job_calculate_cutSize_mm(job_get_stickerSize(bor_code, isAnchor)) / 2.;
        bool hasCabinetModel = isAnchor && bor_job->own_cabinetModel_byte;
        /* Draw clip cut marks in the same pass as the symbol. The PDF backdrop
           is only eight pixels per mm and would shift the 0.50 mm margins. */
        if (!hasCabinetModel && (bor_code->isClip ? shouldDrawSymbol : !bor_page->bor_vectorStream)) {
            for (int horizontalDirection = -1; horizontalDirection <= 1; horizontalDirection += 2)
                for (int verticalDirection = -1; verticalDirection <= 1; verticalDirection += 2) {
                    double edgeHorizontalCoordinate_mm =
                               horizontalCoordinate_mm + horizontalDirection * halfCutSize_mm,
                           edgeVerticalCoordinate_mm =
                               verticalCoordinate_mm + verticalDirection * halfCutSize_mm;
                    render_rectangle(bor_page,
                                     edgeHorizontalCoordinate_mm + (horizontalDirection < 0 ? -2.5 : 0.5),
                                     edgeVerticalCoordinate_mm - .10, 2, .20, inkColor);
                    render_rectangle(bor_page, edgeHorizontalCoordinate_mm - .10,
                                     edgeVerticalCoordinate_mm + (verticalDirection < 0 ? -2.5 : 0.5), .20, 2,
                                     inkColor);
                }
        }
        if (!bor_page->bor_vectorStream && !hasCabinetModel) {
            if (isAnchor)
                render_text(bor_page, horizontalCoordinate_mm + (horizontalCoordinate_mm < 105 ? 28 : -28),
                            verticalCoordinate_mm, 23, 4, bor_positionName_elem[codeIndex], tagColor);
            else
                render_deviceIdentifier(bor_page, bor_code, (int)codeIndex, isPlate,
                                        bor_job->configuration.templateIndex, hasTrayAccessory,
                                        horizontalCoordinate_mm, verticalCoordinate_mm);
        }
        render_matrixCode(bor_page, bor_code, horizontalCoordinate_mm, verticalCoordinate_mm, isAnchor,
                          shouldDrawSymbol, hasCabinetModel);
        if (hasCabinetModel && !bor_page->bor_vectorStream)
            render_cornerMarker(bor_page, bor_job, (int)codeIndex, horizontalCoordinate_mm,
                                verticalCoordinate_mm, true);
    }
    if (!bor_page->bor_vectorStream) {
        if (hasTrayAccessory && !job_is_dualFace(bor_job->configuration.templateIndex))
            render_accessory(bor_page, isPlate);
        render_rectangle(bor_page, 20, 280, 50, .25, inkColor);
        render_rectangle(bor_page, 20, 279, .2, 2, inkColor);
        render_rectangle(bor_page, 69.8, 279, .2, 2, inkColor);
        render_text(bor_page, 45, 284, 50, 3, L"50 mm", inkColor);
    }
}
size_t graphics_calculate_pageCount_page(const job_printJob *bor_job) {
    return (bor_job->codeCount + job_labelCountPerPage_elem - 1) / job_labelCountPerPage_elem;
}
void graphics_render_vectorOverlay(graphics_page *bor_page, const job_printJob *bor_job,
                                   size_t pageIndex_page, FILE *bor_vectorStream) {
    bor_page->bor_vectorStream = bor_vectorStream;
    render_labelSheet(bor_page, bor_job, pageIndex_page, true);
}

/* The printer DC starts at the printable margin. Draw in units of 0.01 mm
   with the same physical paper origin and rectangles as the PDF. */
bool graphics_render_stickerSheet(HDC bor_deviceContext, const job_printJob *bor_job, size_t pageIndex_page) {
    int savedContextIndex = SaveDC(bor_deviceContext);
    if (!savedContextIndex)
        return false;
    graphics_page page = {.own_deviceContext = bor_deviceContext, .scale_pxPerMm = 100};
    bool isSuccessful =
        SetMapMode(bor_deviceContext, MM_ANISOTROPIC) &&
        SetWindowExtEx(bor_deviceContext, 2540, 2540, NULL) &&
        SetViewportExtEx(bor_deviceContext, GetDeviceCaps(bor_deviceContext, LOGPIXELSX),
                         GetDeviceCaps(bor_deviceContext, LOGPIXELSY), NULL) &&
        SetViewportOrgEx(bor_deviceContext, -GetDeviceCaps(bor_deviceContext, PHYSICALOFFSETX),
                         -GetDeviceCaps(bor_deviceContext, PHYSICALOFFSETY), NULL) &&
        SetBkMode(bor_deviceContext, TRANSPARENT);
    if (isSuccessful)
        render_labelSheet(&page, bor_job, pageIndex_page, true);
    return RestoreDC(bor_deviceContext, savedContextIndex) && isSuccessful && !page.hasFailed;
}

static bool create_canvas(graphics_page *bor_page, int width_mm, int height_mm, int scale_pxPerMm) {
    *bor_page = (graphics_page){.width_px = width_mm * scale_pxPerMm,
                                .height_px = height_mm * scale_pxPerMm,
                                .scale_pxPerMm = scale_pxPerMm,
                                .horizontalCenter_mm = width_mm / 2.,
                                .verticalCenter_mm = height_mm / 2.};
    BITMAPINFO bitmapInformation = {.bmiHeader = {.biSize = sizeof(BITMAPINFOHEADER),
                                                  .biWidth = bor_page->width_px,
                                                  .biHeight = -bor_page->height_px,
                                                  .biPlanes = 1,
                                                  .biBitCount = 32,
                                                  .biCompression = BI_RGB}};
    bor_page->own_deviceContext = CreateCompatibleDC(NULL);
    if (!bor_page->own_deviceContext)
        return false;
    bor_page->own_bitmap = CreateDIBSection(bor_page->own_deviceContext, &bitmapInformation, DIB_RGB_COLORS,
                                            (void **)&bor_page->bor_pixelBuffer_byte, NULL, 0);
    if (!bor_page->own_bitmap) {
        graphics_release_page(bor_page);
        return false;
    }
    bor_page->bor_previousObject = SelectObject(bor_page->own_deviceContext, bor_page->own_bitmap);
    SelectObject(bor_page->own_deviceContext, GetStockObject(DC_BRUSH));
    SelectObject(bor_page->own_deviceContext, GetStockObject(NULL_PEN));
    SetBkMode(bor_page->own_deviceContext, TRANSPARENT);
    render_rectangle(bor_page, 0, 0, width_mm, height_mm, paperColor);
    return true;
}

bool graphics_render_page(graphics_page *bor_page, const job_printJob *bor_job, size_t pageIndex_page,
                          int scale_pxPerMm, bool shouldPrint) {
    bool isPlate = bor_job->configuration.labelMode == job_plateMode && !shouldPrint;
    int width_mm = isPlate ? job_get_trayWidth_mm(bor_job->configuration.templateIndex) : 210,
        height_mm = isPlate ? 512 : 297;
    if (!create_canvas(bor_page, width_mm, height_mm, scale_pxPerMm))
        return false;
    if (isPlate)
        render_tray(bor_page, bor_job, false);
    else
        render_labelSheet(bor_page, bor_job, pageIndex_page, !shouldPrint);
    GdiFlush();
    return true;
}

/* Draw directly into the same cropped area that is visible in the preview. */
bool graphics_render_preview(graphics_page *bor_page, const job_printJob *bor_job, size_t pageIndex_page,
                             bool shouldDrawSticker) {
    size_t remainingCodeCount = bor_job->codeCount - pageIndex_page * job_labelCountPerPage_elem;
    int labelMode = shouldDrawSticker && bor_job->configuration.labelMode == job_plateMode
                        ? job_markerMode
                        : bor_job->configuration.labelMode;
    job_previewArea previewArea =
        job_calculate_previewArea(labelMode, (int)min(remainingCodeCount, job_labelCountPerPage_elem));
    if (labelMode == job_plateMode)
        previewArea.width_mm = job_get_trayWidth_mm(bor_job->configuration.templateIndex);
    if (!create_canvas(bor_page, previewArea.width_mm, previewArea.height_mm, previewArea.scale_pxPerMm))
        return false;
    if (labelMode == job_plateMode) {
        render_tray(bor_page, bor_job, true);
        return true;
    } else {
        if (labelMode == job_deviceMode)
            SetViewportOrgEx(bor_page->own_deviceContext, -9 * previewArea.scale_pxPerMm,
                             -7 * previewArea.scale_pxPerMm, NULL);
        render_labelSheet(bor_page, bor_job, pageIndex_page, true);
    }
    GdiFlush();
    size_t byteCount_byte = (size_t)bor_page->width_px * bor_page->height_px * 4;
    for (size_t opacityOffset_byte = 3; opacityOffset_byte < byteCount_byte; opacityOffset_byte += 4)
        bor_page->bor_pixelBuffer_byte[opacityOffset_byte] = 255;
    return true;
}

void graphics_release_page(graphics_page *bor_page) {
    if (bor_page->bor_previousObject)
        SelectObject(bor_page->own_deviceContext, bor_page->bor_previousObject);
    if (bor_page->own_bitmap)
        DeleteObject(bor_page->own_bitmap);
    if (bor_page->own_deviceContext)
        DeleteDC(bor_page->own_deviceContext);
    *bor_page = (graphics_page){0};
}
