// -------------------- filters.cpp --------------------

#include "filters.h"
#include "utils.h"
#include <cmath>
#include <algorithm>
#include <cstring>

using namespace hardware::pipeline;

inline uint8_t clampi(int v) {
    if (v<0) return 0; if (v>255) return 255; return (uint8_t)v;
}

void ColorConverter::process(const FrameBuffer& in, FrameBuffer& out) {
    out.alloc(in.width, in.height);
    for (int y=0;y<in.height;++y) for (int x=0;x<in.width;++x) {
        const Pixel& p = in.data[y*in.width + x];
        uint8_t g = (uint8_t)((0.2126f*p.r + 0.7152f*p.g + 0.0722f*p.b));
        Pixel q{g,g,g};
        out.data[y*in.width + x] = q;
    }
}

void PassThrough::process(const FrameBuffer& in, FrameBuffer& out) {
    out.alloc(in.width, in.height);
    memcpy(out.data, in.data, (size_t)in.width*in.height*sizeof(Pixel));
}

void BlurFilter::process(const FrameBuffer& in, FrameBuffer& out) {
    out.alloc(in.width, in.height);
    int w = in.width, h = in.height;
    for (int y=0;y<h;++y) for (int x=0;x<w;++x) {
        int r=0,g=0,b=0,count=0;
        for (int ky=-1; ky<=1; ++ky) for (int kx=-1; kx<=1; ++kx) {
            int nx = x+kx, ny = y+ky;
            if (nx>=0 && nx<w && ny>=0 && ny<h) {
                const Pixel& p = in.data[ny*w + nx];
                r += p.r; g += p.g; b += p.b; ++count;
            }
        }
        Pixel q{(uint8_t)(r/count), (uint8_t)(g/count), (uint8_t)(b/count)};
        out.data[y*w + x] = q;
    }
}

void SobelFilter::process(const FrameBuffer& in, FrameBuffer& out) {
    out.alloc(in.width, in.height);
    int w = in.width, h = in.height;
    const int gx[3][3] = {{-1,0,1},{-2,0,2},{-1,0,1}};
    const int gy[3][3] = {{-1,-2,-1},{0,0,0},{1,2,1}};

    for (int y=0;y<h;++y) for (int x=0;x<w;++x) {
        int sx=0, sy=0;
        for (int ky=-1; ky<=1; ++ky) for (int kx=-1; kx<=1; ++kx) {
            int nx = x+kx, ny = y+ky;
            int val = 0;
            if (nx>=0 && nx<w && ny>=0 && ny<h) {
                const Pixel& p = in.data[ny*w + nx];
                val = p.r;
            }
            sx += val * gx[ky+1][kx+1];
            sy += val * gy[ky+1][kx+1];
        }
        int mag = (int)std::sqrt((double)(sx*sx + sy*sy));
        uint8_t m = clampi(mag);
        out.data[y*w + x] = Pixel{m,m,m};
    }
}
