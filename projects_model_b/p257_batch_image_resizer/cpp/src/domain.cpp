#include "common.hpp"
#include <algorithm>
using namespace std;
using namespace engine;

pair<i64, i64> ImageRecord::effectiveSize() const {
    if (out_w > 0 && out_h > 0) {
        return {out_w, out_h};
    }
    return {width, height};
}

i64 ImageRecord::area() const {
    pair<i64, i64> size = effectiveSize();
    return size.first * size.second;
}

ImageRecord engine::buildRecord(const string &ident, i64 width, i64 height,
                                const string &fmt, const string &mode) {
    ImageRecord record;
    if (width < 1 || width > MAX_DIM || height < 1 || height > MAX_DIM) {
        return record;
    }
    if (find(FORMATS.begin(), FORMATS.end(), fmt) == FORMATS.end()) {
        return record;
    }
    if (find(MODES.begin(), MODES.end(), mode) == MODES.end()) {
        return record;
    }
    record.ident = ident;
    record.width = width;
    record.height = height;
    record.fmt = fmt;
    record.mode = mode;
    return record;
}

pair<i64, i64> engine::computeResize(const ImageRecord &record, i64 target_w, i64 target_h) {
    if (record.mode == "STRETCH" || record.mode == "CROP") {
        return {target_w, target_h};
    }
    i64 scale_w = (target_w * 10000) / record.width;
    i64 scale_h = (target_h * 10000) / record.height;
    i64 scale = min(scale_w, scale_h);
    i64 out_w = max<i64>(1, (record.width * scale) / 10000);
    i64 out_h = max<i64>(1, (record.height * scale) / 10000);
    return {out_w, out_h};
}
