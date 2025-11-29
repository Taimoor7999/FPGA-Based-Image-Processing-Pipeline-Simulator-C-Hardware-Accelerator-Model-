// -------------------- pipeline.cpp --------------------

#include "pipeline.h"
#include <cstring>
#include <iostream>

using namespace hardware::pipeline;

FrameBuffer::FrameBuffer(int w, int h) : width(0), height(0), data(nullptr) {
    if (w>0 && h>0) alloc(w,h);
}

FrameBuffer::~FrameBuffer() { free(); }

void FrameBuffer::alloc(int w, int h) {
    if (data) free();
    width = w; height = h;
    data = new Pixel[(size_t)w * (size_t)h];
}

void FrameBuffer::free() {
    if (data) delete [] data;
    data = nullptr; width = height = 0;
}

Pipeline::Pipeline() {}
Pipeline::~Pipeline() {}

void Pipeline::addStage(std::unique_ptr<Filter> f) {
    stages.push_back(std::move(f));
}

bool Pipeline::run(FrameBuffer& input, FrameBuffer& output) {
    if (!input.data) return false;
    FrameBuffer a, b;
    a.alloc(input.width, input.height);
    b.alloc(input.width, input.height);

    memcpy(a.data, input.data, (size_t)input.width * input.height * sizeof(Pixel));

    FrameBuffer *cur = &a, *next = &b;
    for (size_t i=0; i<stages.size(); ++i) {
        stages[i]->process(*cur, *next);
#ifdef DEBUG
        debug_dump(*next, ("stage_" + std::to_string(i)).c_str());
#endif
        FrameBuffer* t = cur; cur = next; next = t;
    }

    output.alloc(input.width, input.height);
    memcpy(output.data, cur->data, (size_t)input.width * input.height * sizeof(Pixel));

    a.free(); b.free();
    return true;
}
