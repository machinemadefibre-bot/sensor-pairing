#include "job.h"
#include <stdio.h>
#include <stdlib.h>

/* Cut-ready standalone labels at their native physical size, no external assets. */
bool write_svg(FILE *f, const Job *job,size_t index){
    const unsigned char *bits=job->codes[index].bits;
    const char *local_svg_callerThread_borrowed_char_ptrConst_caption_id_x=job->member_job_callerThread_owned_char_ptr_caption_cabinet_x;
    LabelSize size=local_svg_callerThread_borrowed_char_ptrConst_caption_id_x?(LabelSize){20,3}:label_size(job->cfg.mode==MARKS);
    int n=bits[0],side=cut_size(size);
    double pad=size.margin,step=(double)size.ink/n;
    fprintf(f,"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%dmm\" height=\"%dmm\" viewBox=\"0 0 %d %d\">\n",
        side,side,side,side);
    if(local_svg_callerThread_borrowed_char_ptrConst_caption_id_x){
        static const char *const position[]={"左上 TL","右上 TR","右下 BR","左下 BL"};
        fprintf(f,"<rect width=\"26\" height=\"26\" fill=\"white\" stroke=\"#999\" stroke-width=\".12\"/>\n"
                  "<svg x=\"1\" width=\"24\" height=\"26\" overflow=\"hidden\">"
                  "<g font-family=\"Microsoft YaHei UI,sans-serif\" text-anchor=\"middle\" font-weight=\"600\">"
                  "<text x=\"12\" y=\"2.08\" font-size=\"1.90\">%s</text>"
                  "<text x=\"12\" y=\"24.58\" dominant-baseline=\"central\" font-size=\"%.3f\">",
                  position[index],internal_label_callerThread_x_double_function_size_caption_mm(local_svg_callerThread_borrowed_char_ptrConst_caption_id_x));
        for(;*local_svg_callerThread_borrowed_char_ptrConst_caption_id_x;local_svg_callerThread_borrowed_char_ptrConst_caption_id_x++){
            switch(*local_svg_callerThread_borrowed_char_ptrConst_caption_id_x){
            case '&':fputs("&amp;",f);break;
            case '<':fputs("&lt;",f);break;
            case '>':fputs("&gt;",f);break;
            default:if((unsigned char)*local_svg_callerThread_borrowed_char_ptrConst_caption_id_x>=32)fputc(*local_svg_callerThread_borrowed_char_ptrConst_caption_id_x,f);
            }
        }
        fputs("</text></g></svg>\n",f);
    }else fputs("<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n",f);
    fprintf(f,"<path transform=\"translate(%.1f %.1f) scale(%.10f)\" fill=\"black\" d=\"",
            pad,pad,step);
    for(int r=0;r<n;r++){
        for(int c=0;c<n;){
            if(!cell(bits,c,r)){c++;continue;}
            int a=c;
            do{c++;}while(c<n && cell(bits,c,r));
            fprintf(f,"M%d %dh%dv1H%dz",a,r,c-a,a);
        }
    }
    fputs("\"/>\n</svg>\n",f);
    return !ferror(f);
}
