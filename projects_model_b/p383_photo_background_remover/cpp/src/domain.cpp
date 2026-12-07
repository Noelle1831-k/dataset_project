// Domain entity construction and invariant checks.

#include "common.hpp"

namespace engine {

bool validDimension(i64 value) {
    return value >= 1 && value <= MAX_DIM;
}

bool validColor(i64 value) {
    return value >= COLOR_MIN && value <= COLOR_MAX;
}

std::string upperText(const std::string& text) {
    std::string result = text;
    for (char& ch : result) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return result;
}

bool modeOf(const std::string& text, std::string& mode) {
    std::string upper = upperText(text);
    if (upper == "CUTOUT" || upper == "REFINE" || upper == "REPLACE") {
        mode = upper;
        return true;
    }
    return false;
}

Photo buildPhoto(const std::string& pid, int w, int h, i64 bg) {
    Photo photo;
    photo.pid = pid;
    photo.w = w;
    photo.h = h;
    photo.version = 0;
    const int pixels = w * h;
    photo.colors.assign(static_cast<std::size_t>(pixels), bg);
    photo.masks.assign(static_cast<std::size_t>(pixels), 0);
    return photo;
}

bool checkInvariants(const Photo& photo) {
    const std::size_t pixels = static_cast<std::size_t>(photo.w * photo.h);
    if (photo.colors.size() != pixels || photo.masks.size() != pixels) {
        return false;
    }
    for (int mask : photo.masks) {
        if (mask != 0 && mask != 1) {
            return false;
        }
    }
    return true;
}

}  // namespace engine
