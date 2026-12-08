#include "common.hpp"

using namespace std;
using namespace engine;

Image engine::adjust_pixels(const Image& image, int brightness, int contrast) {
    Image result = image;
    result.px.clear();
    for (unsigned char byte : image.px) {
        const i64 value = static_cast<i64>(byte);
        const i64 shifted = value + brightness + trunc_div((value - 128) * contrast, 100);
        result.px.push_back(static_cast<unsigned char>(clamp_int(shifted)));
    }
    return result;
}

Image engine::filter_pixels(const Image& image, const string& name) {
    Image result = image;
    result.px.clear();
    for (unsigned char byte : image.px) {
        int value = static_cast<int>(byte);
        int output = 0;
        if (name == "invert") {
            output = 255 - value;
        } else if (name == "solarize") {
            output = value >= 128 ? 255 - value : value;
        } else if (name == "posterize") {
            output = (value / 32) * 32;
        } else {
            output = value >= 128 ? 255 : 0;
        }
        result.px.push_back(static_cast<unsigned char>(clamp_int(output)));
    }
    return result;
}

Image engine::crop_image(const Image& image, int x, int y, int width, int height) {
    Image result;
    result.id = image.id;
    result.w = width;
    result.h = height;
    for (int row = y; row < y + height; ++row) {
        const int base = row * image.w;
        result.px.insert(result.px.end(), image.px.begin() + base + x,
                         image.px.begin() + base + x + width);
    }
    return result;
}

Image engine::resize_image(const Image& image, int width, int height) {
    Image result;
    result.id = image.id;
    result.w = width;
    result.h = height;
    for (int y = 0; y < height; ++y) {
        const int source_y = (y * image.h) / height;
        for (int x = 0; x < width; ++x) {
            const int source_x = (x * image.w) / width;
            result.px.push_back(image.px[source_y * image.w + source_x]);
        }
    }
    return result;
}

Image engine::apply_mode(const Image& image, const string& mode,
                         const vector<string>& args) {
    if (mode == "adjust") {
        return adjust_pixels(image, stoi(args[0]), stoi(args[1]));
    }
    if (mode == "filter") {
        return filter_pixels(image, args[0]);
    }
    if (mode == "crop") {
        return crop_image(image, stoi(args[0]), stoi(args[1]),
                          stoi(args[2]), stoi(args[3]));
    }
    return resize_image(image, stoi(args[0]), stoi(args[1]));
}
