#include "common.hpp"
#include <cstdlib>

namespace engine {

bool inRange(i64 value, i64 low, i64 high) {
    return low <= value && value <= high;
}

bool validFilter(const std::string& name) {
    return name == "NONE" || name == "GRAY" || name == "SEPIA" ||
           name == "BLUR" || name == "SHARPEN";
}

bool validShape(const std::string& kind) {
    return kind == "RECT" || kind == "CIRCLE" || kind == "TRIANGLE" ||
           kind == "LINE";
}

i64 filterCode(const std::string& name) {
    if (name == "GRAY") return 1;
    if (name == "SEPIA") return 2;
    if (name == "BLUR") return 3;
    if (name == "SHARPEN") return 4;
    return 0;
}

i64 editCode(const std::string& operation) {
    if (operation == "CROP") return 1;
    if (operation == "RESIZE") return 2;
    if (operation == "ROTATE") return 3;
    if (operation == "BRIGHT") return 4;
    if (operation == "CONTRAST") return 5;
    if (operation == "FILTER") return 6;
    if (operation == "TEXT") return 7;
    if (operation == "SHAPE") return 8;
    return 0;
}

i64 checksumSeed(i64 width, i64 height, i64 background) {
    return (width * 100003 + height * 100019 + background * 1009 + 17) %
           HASH_MOD;
}

Image newImage(const std::string& id, i64 width, i64 height, i64 background) {
    Image image;
    image.id = id;
    image.width = width;
    image.height = height;
    image.bg = background;
    image.checksum = checksumSeed(width, height, background);
    return image;
}

Image cloneImage(const Image& source) {
    Image copy = source;
    return copy;
}

i64 ink(const Image& image) {
    return image.textlen * 10 + image.area;
}

void stamp(Image& image, const std::string& operation, i64 first, i64 second) {
    image.revision += 1;
    i64 mixed = image.checksum * 131 + editCode(operation) * 1009;
    mixed += std::llabs(first) * 17 + std::llabs(second) * 13;
    mixed += image.revision * 37;
    image.checksum = mixed % HASH_MOD;
}

std::string stateName(const Image& image) {
    return image.active ? "active" : "removed";
}

}  // namespace engine
