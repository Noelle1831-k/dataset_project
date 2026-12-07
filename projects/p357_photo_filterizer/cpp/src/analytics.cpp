#include "app.hpp"

#include <algorithm>

using namespace std;

int luma(int red, int green, int blue) {
    return (red * 299 + green * 587 + blue * 114) / 1000;
}

void channelMeans(const Image &image, int &meanRed, int &meanGreen, int &meanBlue) {
    long long sumRed = 0;
    long long sumGreen = 0;
    long long sumBlue = 0;
    for (int idx = 0; idx < image.count; idx += 1) {
        int base = idx * CHANNELS;
        sumRed += image.pixels[base];
        sumGreen += image.pixels[base + 1];
        sumBlue += image.pixels[base + 2];
    }
    meanRed = static_cast<int>(sumRed / image.count);
    meanGreen = static_cast<int>(sumGreen / image.count);
    meanBlue = static_cast<int>(sumBlue / image.count);
}

int meanLuma(const Image &image) {
    long long total = 0;
    for (int idx = 0; idx < image.count; idx += 1) {
        int base = idx * CHANNELS;
        total += luma(image.pixels[base], image.pixels[base + 1], image.pixels[base + 2]);
    }
    return static_cast<int>(total / image.count);
}

void lumExtremes(const Image &image, int &low, int &high) {
    low = 256;
    high = -1;
    for (int idx = 0; idx < image.count; idx += 1) {
        int base = idx * CHANNELS;
        int tone = luma(image.pixels[base], image.pixels[base + 1], image.pixels[base + 2]);
        if (tone < low) {
            low = tone;
        }
        if (tone > high) {
            high = tone;
        }
    }
}

int checksum(const Image &image) {
    long long acc = 0;
    int total = image.count * CHANNELS;
    for (int idx = 0; idx < total; idx += 1) {
        acc = (acc + static_cast<long long>(idx + 1) * image.pixels[idx]) % CHECKSUM_MOD;
    }
    return static_cast<int>(acc);
}

string previewLine(const Image &image) {
    int meanRed = 0;
    int meanGreen = 0;
    int meanBlue = 0;
    int low = 0;
    int high = 0;
    channelMeans(image, meanRed, meanGreen, meanBlue);
    lumExtremes(image, low, high);
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "OK PREVIEW %s %d %d %d %d %d %d %d %d %d",
             image.ident.c_str(), image.width, image.height, meanRed, meanGreen, meanBlue,
             meanLuma(image), low, high, checksum(image));
    return string(buffer);
}
