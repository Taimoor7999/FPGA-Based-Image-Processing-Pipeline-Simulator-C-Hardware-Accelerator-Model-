#include "utils.h"
#include <fstream>
#include <stdexcept>
#include <iostream>

namespace hardware {
namespace pipeline {

bool readPPM(const std::string& filename, FrameBuffer& fb) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Failed to open input file\n";
        return false;
    }

    std::string magic;
    file >> magic;
    if (magic != "P6") {
        std::cerr << "Not a P6 PPM file\n";
        return false;
    }

    int w, h, maxv;
    file >> w >> h >> maxv;
    file.ignore(1);  // skip whitespace

    fb.width = w;
    fb.height = h;
    fb.data = new Pixel[w * h];

    file.read(reinterpret_cast<char*>(fb.data), w * h * 3);
    return true;
}

bool writePPM(const std::string& filename, const FrameBuffer& fb) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Failed to open output file\n";
        return false;
    }

    file << "P6\n" << fb.width << " " << fb.height << "\n255\n";
    file.write(reinterpret_cast<const char*>(fb.data), fb.width * fb.height * 3);

    return true;
}

} // namespace pipeline
} // namespace hardware

