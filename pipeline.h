// --------------------pipeline.h --------------------

#ifndef FPGA_PIPELINE_H
#define FPGA_PIPELINE_H

#include <cstdint>
#include <vector>
#include <memory>

namespace hardware {
namespace pipeline {

typedef uint8_t u8;

typedef struct Pixel {
    u8 r, g, b;
} Pixel;

struct FrameBuffer {
    int width;
    int height;
    Pixel* data;  

    FrameBuffer(int w = 0, int h = 0);
    ~FrameBuffer();
    void alloc(int w, int h);
    void free();
    inline Pixel& at(int x, int y) { return data[y*width + x]; }
};

class Filter {
public:
    virtual ~Filter() {}
    virtual void process(const FrameBuffer& in, FrameBuffer& out) = 0;
};

class Pipeline {
public:
    Pipeline();
    ~Pipeline();

    void addStage(std::unique_ptr<Filter> f);
    bool run(FrameBuffer& input, FrameBuffer& output);

private:
    std::vector<std::unique_ptr<Filter>> stages;
};

} 
} 

#endif 
