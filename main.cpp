#include <iostream>
#include <vector>
#include <cstdio>
#include <fstream>

int main() {
    const char* ffmpegCmd =
        "ffmpeg -i input.mp4 -vf fps=1 -f rawvideo -pix_fmt rgb24 -";

    FILE* pipe = _popen(ffmpegCmd, "rb");
    if (!pipe) {
        std::cerr << "Failed to run ffmpeg\n";
        return 1;
    }

    int width = 640;
    int height = 360;
    int frameSize = width * height * 3;

    std::vector<unsigned char> buffer(frameSize);
    std::vector<unsigned char> avgColors;

    while (fread(buffer.data(), 1, frameSize, pipe) == frameSize) {
        long long rSum = 0, gSum = 0, bSum = 0;
        for (int i = 0; i < frameSize; i += 3) {
            rSum += buffer[i];
            gSum += buffer[i + 1];
            bSum += buffer[i + 2];
        }
        int totalPixels = width * height;
        avgColors.push_back(static_cast<unsigned char>(rSum / totalPixels));
        avgColors.push_back(static_cast<unsigned char>(gSum / totalPixels));
        avgColors.push_back(static_cast<unsigned char>(bSum / totalPixels));
    }

    _pclose(pipe);

    int outHeight = 200;
    int outWidth = avgColors.size() / 3;

    std::ofstream out("result.ppm", std::ios::binary);
    out << "P6\n" << outWidth << " " << outHeight << "\n255\n";

    for (int y = 0; y < outHeight; ++y) {
        for (int x = 0; x < outWidth; ++x) {
            out.write(reinterpret_cast<char*>(&avgColors[x * 3]), 3);
        }
    }

    out.close();
    std::cout << "Saved result.ppm\n";
    return 0;
}