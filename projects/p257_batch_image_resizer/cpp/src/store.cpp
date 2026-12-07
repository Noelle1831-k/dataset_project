#include "app.hpp"

static int channelsFor(const std::string &fmt) {
    if (fmt == "PNG") {
        return 4;
    }
    return 3;
}

static long long formatBasis(const std::string &fmt) {
    if (fmt == "PNG") {
        return 6000;
    }
    if (fmt == "GIF") {
        return 5000;
    }
    return 3500;
}

static long long algoBasis(const std::string &algo) {
    if (algo == "LANCZOS") {
        return 12500;
    }
    if (algo == "BILINEAR") {
        return 11000;
    }
    return 10000;
}

Image createImage(int image_id, const std::string &fmt, int src_w, int src_h,
                  int box_w, int box_h, int out_w, int out_h) {
    Image item;
    item.image_id = image_id;
    item.fmt = fmt;
    item.src_w = src_w;
    item.src_h = src_h;
    item.box_w = box_w;
    item.box_h = box_h;
    item.mode = "FIT";
    item.algo = "BILINEAR";
    item.status = "PENDING";
    item.out_w = out_w;
    item.out_h = out_h;
    item.out_bytes = 0;
    item.saved = 0;
    return item;
}

long long sourceBytes(const Image &item) {
    long long pixels = static_cast<long long>(item.src_w) * item.src_h;
    return pixels * channelsFor(item.fmt);
}

long long estimateBytes(const Image &item) {
    long long pixels = static_cast<long long>(item.out_w) * item.out_h;
    long long value = pixels * channelsFor(item.fmt);
    value = value * formatBasis(item.fmt);
    value = value * algoBasis(item.algo);
    value /= 100000000LL;
    if (value < 1) {
        value = 1;
    }
    return value;
}

Image *findImage(State &state, int image_id) {
    std::map<int, Image>::iterator found = state.images.find(image_id);
    if (found == state.images.end()) {
        return NULL;
    }
    return &found->second;
}
