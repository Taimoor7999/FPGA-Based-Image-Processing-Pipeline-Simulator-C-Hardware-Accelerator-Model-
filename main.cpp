// -------------------- main.cpp --------------------

#include <iostream>
#include <memory>
#include "pipeline.h"
#include "filters.h"
#include "utils.h"

using namespace hardware::pipeline;

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " input.ppm output.ppm\n";
        return 1;
    }

    std::string infile = argv[1];
    std::string outfile = argv[2];

    FrameBuffer input;
    if (!readPPM(infile, input)) {
        std::cerr << "Failed to read input: "<< infile <<"\n";
        return 2;
    }

    Pipeline pipe;
    pipe.addStage(std::make_unique<ColorConverter>());
    pipe.addStage(std::make_unique<BlurFilter>());
    pipe.addStage(std::make_unique<SobelFilter>());

    FrameBuffer output;
    if (!pipe.run(input, output)) {
        std::cerr << "Pipeline failed\n";
        return 3;
    }

    if (!writePPM(outfile, output)) {
        std::cerr << "Failed to write output: "<< outfile <<"\n";
        return 4;
    }

    std::cout << "Pipeline complete. Output: " << outfile << "\n";
    return 0;
}

