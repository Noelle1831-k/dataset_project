#include "common.hpp"

using namespace std;
using namespace engine;

Image engine::make_image(const string &id, int width, int height, int bg) {
    if (width < 1 || height < 1 || width > MAX_SIDE || height > MAX_SIDE) {
        throw Failure(Status::BadArg, "OUT_OF_BOUNDS");
    }
    int area = width * height;
    if (area > MAX_AREA || bg < 0 || bg > 0xFFFFFF) {
        throw Failure(Status::BadArg, "OUT_OF_BOUNDS");
    }
    Image image;
    image.id = id;
    image.width = width;
    image.height = height;
    image.area = area;
    image.base_bg = bg;
    image.bg = bg;
    image.mask.assign(static_cast<size_t>(area), 0);
    return image;
}

int engine::erased_count(const Image &image) {
    int total = 0;
    for (uint8_t flag : image.mask) {
        total += static_cast<int>(flag);
    }
    return total;
}

int engine::coverage_bp(const Image &image) {
    i64 erased = static_cast<i64>(erased_count(image));
    i64 area = static_cast<i64>(image.area);
    return static_cast<int>((erased * 10000) / area);
}

string engine::state_of(const Image &image) {
    int coverage = coverage_bp(image);
    if (coverage == 0) {
        return UNTOUCHED;
    }
    if (coverage == 10000) {
        return READY;
    }
    return EDITING;
}

bool engine::valid_rect(const Image &image, int x, int y, int w, int h) {
    return x >= 0 && y >= 0 && w >= 1 && h >= 1 &&
           x + w <= image.width && y + h <= image.height;
}

