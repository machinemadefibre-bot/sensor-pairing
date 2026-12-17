#ifndef PAIR_RECOVER_H
#define PAIR_RECOVER_H

/* Coordinate (0,0) is the centre of the first module. The axes are the
   measured module vectors, so rotation and unequal scales are retained. */
typedef struct { Point origin, u, v; } ModuleGrid;

static Point finder_center(const struct quirc_capstone *c) {
    Point p={0};
    for (int i=0;i<4;i++) {
        p.x+=.25*c->corners[i].x;
        p.y+=.25*c->corners[i].y;
    }
    return p;
}
static inline Point shifted(Point p,Point u,Point v,double x,double y) {
    return (Point){p.x+x*u.x+y*v.x,p.y+x*u.y+y*v.y};
}
static ModuleGrid module_grid(const Point p[3],int n) {
    double k=1./(n-7);
    Point u={(p[2].x-p[1].x)*k,(p[2].y-p[1].y)*k};
    Point v={(p[0].x-p[1].x)*k,(p[0].y-p[1].y)*k};
    return (ModuleGrid){shifted(p[1],u,v,-3,-3),u,v};
}
static inline int cell_luma(const ModuleGrid *g,const uint8_t *src,double x,double y) {
    Point p=shifted(g->origin,g->u,g->v,x,y);
    return sample_gray(src,qw,qh,p.x,p.y);
}
static inline int ring(int x,int y) {
    int dx=abs(x-3),dy=abs(y-3);
    return dx>dy?dx:dy;
}
static inline int white_finder(int x,int y) {
    int r=ring(x,y);
    return r==2 || r==4;
}

/* Only the regular QR function patterns determine the fit. The three
   finders include their inward separator. Versions >=2 have an alignment
   pattern centred at (n-7,n-7), even if other alignment patterns exist. */
static int fit_score(const ModuleGrid *g,const uint8_t *src,int n) {
    int score=0;
    for (int y=0;y<8;y++) for (int x=0;x<8;x++) {
        int sum=cell_luma(g,src,x,y)+cell_luma(g,src,n-1-x,y)+cell_luma(g,src,x,n-1-y);
        score+=white_finder(x,y)?sum:-sum;
    }
    for (int i=8;i<n-8;i++)
        score+=(i&1?1:-1)*(cell_luma(g,src,6,i)+cell_luma(g,src,i,6));
    if (n>21)
        for (int y=0;y<5;y++) for (int x=0;x<5;x++)
            score+=(ring(x+1,y+1)==1?1:-1)*cell_luma(g,src,n-9+x,n-9+y);
    return score;
}
static ModuleGrid refine_grid(Point p[3],int n,const uint8_t *src) {
    ModuleGrid g=module_grid(p,n);
    int best=fit_score(&g,src,n);
    /* Search inside one module in decreasing steps. Each accepted
       displacement improves agreement with the fixed patterns. */
    for (double step=.5;step>=1./32;step*=.5) {
        for (int cap=0;cap<3;cap++) {
            Point start=p[cap],next=start;
            ModuleGrid old=g;
            for (int y=-1;y<=1;y++) for (int x=-1;x<=1;x++) {
                if (!x&&!y) continue;
                p[cap]=shifted(start,old.u,old.v,step*x,step*y);
                ModuleGrid candidate=module_grid(p,n);
                int score=fit_score(&candidate,src,n);
                if (score>best) {
                    best=score;
                    g=candidate;
                    next=p[cap];
                }
            }
            p[cap]=next;
        }
    }
    return g;
}

/* Do not promote a geometric hypothesis unless the image supports every
   part of all three finders: dark centre, white ring and dark rim. */
static int finder_present(const int *levels,int n,int x0,int y0,double threshold) {
    int vote[3]={0};
    for (int y=0;y<7;y++) for (int x=0;x<7;x++) {
        int r=ring(x,y);
        int dark=levels[(y0+y)*n+x0+x]<threshold;
        vote[r<2?0:r-1]+=dark==(r!=2)?1:-1;
    }
    return vote[0]>0 && vote[1]>0 && vote[2]>0;
}
static int recover(Point p[3],int n,const uint8_t *src,struct quirc_code *q,struct quirc_data *d) {
    ModuleGrid g=refine_grid(p,n,src);
    int levels[QUIRC_MAX_GRID_SIZE*QUIRC_MAX_GRID_SIZE];
    int contrast[QUIRC_MAX_GRID_SIZE*QUIRC_MAX_GRID_SIZE];
    /* Sample the central patch at the same offsets as the quirc fit.
       Square the sum to approximate linear light. The common divisor
       cancels during thresholding. 12*(9*255)^2 fits in a signed int. */
    for (int y=0;y<n;y++) for (int x=0;x<n;x++) {
        int sum=0;
        for (int j=-1;j<=1;j++) for (int i=-1;i<=1;i++)
            sum+=cell_luma(&g,src,x+i*.2,y+j*.2);
        levels[y*n+x]=sum*sum;
    }
    /* Unsharp masking in module units, with replicated outer edges. */
    for (int y=0;y<n;y++) for (int x=0;x<n;x++) {
        int i=y*n+x;
        int sum=levels[x?i-1:i]+levels[x+1<n?i+1:i]+levels[y?i-n:i]+levels[y+1<n?i+n:i];
        contrast[i]=12*levels[i]-2*sum;
    }
    double colors[2]={0};
    for (int y=0;y<8;y++) for (int x=0;x<8;x++)
        colors[white_finder(x,y)]+=contrast[y*n+x]+contrast[y*n+n-1-x]+contrast[(n-1-y)*n+x];
    /* Each 8x8 finder and separator contains 33 dark and 31 white cells. */
    double black=colors[0]/99, white=colors[1]/93;
    double threshold=.5*(black+white);
    if (white<=black || !finder_present(contrast,n,0,0,threshold) ||
        !finder_present(contrast,n,n-7,0,threshold) ||
        !finder_present(contrast,n,0,n-7,threshold)) return 0;

    memset(q,0,sizeof *q);
    q->size=n;
    for (int i=0;i<n*n;i++)
        q->cell_bitmap[i>>3]|=(contrast[i]<threshold)<<(i&7);
    if (!decode_grid(q,d)) return 0;
    for (int j=0;j<4;j++) {
        Point c=shifted(g.origin,g.u,g.v,((j==1||j==2)?n:0)-.5,(j>=2?n:0)-.5);
        q->corners[j]=(struct quirc_point){lround(c.x),lround(c.y)};
    }
    return 1;
}

/* Perspective estimates from individual softened finder rims may diverge.
   In a rectified area, build QR proposals from comparable finder widths
   and centre spacing. Reuse quirc's 20% neighbour tolerance. */
typedef struct { Point center; double width; } Finder;
static Finder measured_finder(const struct quirc_capstone *c) {
    double perimeter=0;
    for (int i=0;i<4;i++) {
        struct quirc_point a=c->corners[i],b=c->corners[(i+1)%4];
        perimeter+=hypot(b.x-a.x,b.y-a.y);
    }
    return (Finder){finder_center(c),perimeter*.25+1};
}
static int match_finders(const Finder *f,uint8_t *used,int i,int j,
                         struct quirc_code *q,struct quirc_data *d,struct quirc_grid *parameter_grid_workerThread_borrowed_structQuircGrid_ptr_output_match_x) {
    if (fabs(f[i].width-f[j].width)>.2*fmax(f[i].width,f[j].width)) return 0;
    Point a=f[i].center,b=f[j].center;
    Point u={b.x-a.x,b.y-a.y},v={-u.y,u.x};
    double span=hypot(u.x,u.y),width_sum=f[i].width+f[j].width;
    /* The observed segment may be a diagonal or either leg. Each
       proposal must independently recover the third finder in gray. */
    Point proposed[]={
        {(a.x+b.x-v.x)*.5,(a.y+b.y-v.y)*.5},
        {a.x+v.x,a.y+v.y},{a.x-v.x,a.y-v.y}
    };
    for (int t=0;t<3;t++) {
        Point third=proposed[t];
        if (!(third.x>=0 && third.y>=0 && third.x<qw && third.y<qh)) continue;
        double arm=t?span:span*sqrt(.5);
        double estimate=7+14*arm/width_sum;
        int n=17+4*(int)round((estimate-17)*.25);
        if (n<21 || n>QUIRC_MAX_GRID_SIZE) continue;
        double closest=.2*arm;
        int found=-1;
        for (int k=0;k<qr->num_capstones;k++) {
            if (k==i || k==j || used[k]) continue;
            double dist=hypot(third.x-f[k].center.x,third.y-f[k].center.y);
            if (dist<closest) {closest=dist;found=k;}
        }
        if (parameter_grid_workerThread_borrowed_structQuircGrid_ptr_output_match_x && found<0) continue;
        if (found>=0) third=f[found].center;
        /* Use the same BL, TL, TR order for fitting and reporting. The
           third centre may be estimated only when decoding a device. */
        const Point local_grid_workerThread_owned_structPoint_array3_points_centres_px[3] = {a, b, third};
        const int local_grid_workerThread_owned_int_array3_ids_caps_x[3] = {i, j, found};
        static const unsigned local_grid_workerThread_owned_unsignedInt_array3x3_order_roles_x[3][3] = {{0, 2, 1}, {2, 0, 1}, {1, 0, 2}};
        const unsigned *local_grid_workerThread_borrowed_unsignedInt_ptrConst_map_order_x = local_grid_workerThread_owned_unsignedInt_array3x3_order_roles_x[t];
        Point points[3];
        for (int local_grid_workerThread_owned_int_value_index_k_x = 0; local_grid_workerThread_owned_int_value_index_k_x < 3;
             local_grid_workerThread_owned_int_value_index_k_x++)
            points[local_grid_workerThread_owned_int_value_index_k_x] = local_grid_workerThread_owned_structPoint_array3_points_centres_px
                [local_grid_workerThread_borrowed_unsignedInt_ptrConst_map_order_x[local_grid_workerThread_owned_int_value_index_k_x]];
        ModuleGrid initial = module_grid(points, n);
        if (fit_score(&initial, work, n) <= 0 || !recover(points, n, work, q, d))
            continue;
        if (parameter_grid_workerThread_borrowed_structQuircGrid_ptr_output_match_x) {
            for (int local_grid_workerThread_owned_int_value_index_k_x = 0; local_grid_workerThread_owned_int_value_index_k_x < 3;
                 local_grid_workerThread_owned_int_value_index_k_x++)
                parameter_grid_workerThread_borrowed_structQuircGrid_ptr_output_match_x->caps[local_grid_workerThread_owned_int_value_index_k_x] =
                    local_grid_workerThread_owned_int_array3_ids_caps_x
                        [local_grid_workerThread_borrowed_unsignedInt_ptrConst_map_order_x[local_grid_workerThread_owned_int_value_index_k_x]];
            parameter_grid_workerThread_borrowed_structQuircGrid_ptr_output_match_x->grid_size = n;
        }
        used[i] = used[j] = 1;
        if (found >= 0)
            used[found] = 1;
        return 1;
    }
    return 0;
}

#endif
