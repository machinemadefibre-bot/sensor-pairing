#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include "job.h"
typedef struct {
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ old;
    unsigned char *pixels;
    int width,height;
    double scale,cx,cy;
    FILE *vector;
    bool failed;
    bool member_draw_callerThread_x_bool_value_flag_alpha_x;
} Page;
size_t pages(const Job *job);
bool draw_page(Page *p, const Job *job, size_t page, int scale, bool print);
bool draw_preview(Page *p,const Job *job,size_t page,bool stickers);
bool draw_stickers(HDC dc,const Job *job,size_t page);
void release_page(Page *p);
void overlays(Page *p,const Job *job,size_t page,FILE *vector);
enum {PDF, PNG, SVG};
int format_of(const wchar_t *ext);
bool save_image(const Job *job, const wchar_t *path,int format,size_t page);
