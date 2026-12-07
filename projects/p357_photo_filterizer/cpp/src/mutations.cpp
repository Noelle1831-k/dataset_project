#include "app.hpp"

using namespace std;

int clamp8(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

int blendChannel(int channel, int target, int intensity) {
    int weighted = (100 - intensity) * channel;
    weighted += intensity * target;
    return clamp8(weighted / 100);
}

bool targetFor(const string &name, int red, int green, int blue, int *out) {
    if (name == "bw") {
        int tone = luma(red, green, blue);
        out[0] = tone;
        out[1] = tone;
        out[2] = tone;
        return true;
    }
    if (name == "sepia") {
        out[0] = (393 * red + 769 * green + 119 * blue) / 1000;
        out[1] = (196 * red + 687 * green + 169 * blue) / 1000;
        out[2] = (68 * red + 534 * green + 24 * blue) / 1000;
        return true;
    }
    if (name == "vintage") {
        out[0] = (85 * red + 15 * green) / 100 + 30;
        out[1] = (10 * red + 90 * green) / 100 + 10;
        out[2] = (20 * green + 80 * blue) / 100 + 25;
        return true;
    }
    if (name == "invert") {
        out[0] = 255 - red;
        out[1] = 255 - green;
        out[2] = 255 - blue;
        return true;
    }
    if (name == "artistic") {
        out[0] = (blue / 64) * 64 + 32;
        out[1] = (red / 64) * 64 + 16;
        out[2] = (green / 64) * 64;
        return true;
    }
    return false;
}

string applyFilter(Store &store, Image &image, const string &name, int intensity) {
    if (!pushSnapshot(store, image)) {
        return "ERR HISTORY_FULL";
    }
    int targets[3] = {0, 0, 0};
    for (int idx = 0; idx < image.count; idx += 1) {
        int base = idx * CHANNELS;
        int red = image.pixels[base];
        int green = image.pixels[base + 1];
        int blue = image.pixels[base + 2];
        if (!targetFor(name, red, green, blue, targets)) {
            return "ERR BAD_FILTER";
        }
        image.pixels[base] = blendChannel(red, targets[0], intensity);
        image.pixels[base + 1] = blendChannel(green, targets[1], intensity);
        image.pixels[base + 2] = blendChannel(blue, targets[2], intensity);
    }
    image.lastFilter = name;
    image.applied += 1;
    int tone = meanLuma(image);
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "OK FILTER %s %s %d %d", image.ident.c_str(), name.c_str(), intensity, tone);
    return string(buffer);
}
