// -------------------- filters.h --------------------

#ifndef FPGA_FILTERS_H
#define FPGA_FILTERS_H

#include "pipeline.h"

namespace hardware {
namespace pipeline {

class ColorConverter : public Filter {
public:
    void process(const FrameBuffer& in, FrameBuffer& out) override;
};

class BlurFilter : public Filter {
public:
    void process(const FrameBuffer& in, FrameBuffer& out) override;
};

class SobelFilter : public Filter {
public:
    void process(const FrameBuffer& in, FrameBuffer& out) override;
};

class PassThrough : public Filter {
public:
    void process(const FrameBuffer& in, FrameBuffer& out) override;
};

} 
} 
#endif 

