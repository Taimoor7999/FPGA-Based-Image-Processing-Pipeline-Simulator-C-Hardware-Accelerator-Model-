#ifndef FPGA_UTILS_H
#define FPGA_UTILS_H

#include <string>
#include "pipeline.h"

namespace hardware {
namespace pipeline {

bool readPPM(const std::string& filename, FrameBuffer& fb);
bool writePPM(const std::string& filename, const FrameBuffer& fb);

} 
} 

#endif
