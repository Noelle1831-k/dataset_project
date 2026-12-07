// Raster rollups: counts, percentiles and the INSPECT line formatter.

#include "common.hpp"

namespace engine {
using namespace std;

int subjectCount(const Photo& photo) {
    int total = 0;
    for (int mask : photo.masks) {
        if (mask == 1) {
            total += 1;
        }
    }
    return total;
}

int removedCount(const Photo& photo) {
    int total = 0;
    for (i64 color : photo.colors) {
        if (color == TRANSPARENT) {
            total += 1;
        }
    }
    return total;
}

i64 coverageBp(const Photo& photo) {
    const i64 pixels = static_cast<i64>(photo.w) * photo.h;
    if (pixels == 0) {
        return 0;
    }
    return static_cast<i64>(subjectCount(photo)) * 10000 / pixels;
}

vector<i64> subjectColors(const Photo& photo) {
    vector<i64> values;
    for (size_t i = 0; i < photo.colors.size(); ++i) {
        if (photo.masks[i] == 1 && photo.colors[i] >= 0) {
            values.push_back(photo.colors[i]);
        }
    }
    sort(values.begin(), values.end());
    return values;
}

i64 meanColor(const Photo& photo) {
    const vector<i64> values = subjectColors(photo);
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 percentile(const Photo& photo, int pct) {
    const vector<i64> values = subjectColors(photo);
    if (values.empty()) {
        return 0;
    }
    i64 index = static_cast<i64>(values.size()) * pct / 100;
    if (index >= static_cast<i64>(values.size())) {
        index = static_cast<i64>(values.size()) - 1;
    }
    return values[static_cast<size_t>(index)];
}

BoundingBox boundingBox(const Photo& photo) {
    BoundingBox box;
    int minX = photo.w;
    int minY = photo.h;
    int maxX = -1;
    int maxY = -1;
    for (int y = 0; y < photo.h; ++y) {
        for (int x = 0; x < photo.w; ++x) {
            if (photo.masks[static_cast<size_t>(y * photo.w + x)] != 1) {
                continue;
            }
            minX = min(x, minX);
            minY = min(y, minY);
            maxX = max(x, maxX);
            maxY = max(y, maxY);
        }
    }
    if (maxX < 0) {
        return box;
    }
    box.present = true;
    box.x0 = minX;
    box.y0 = minY;
    box.x1 = maxX;
    box.y1 = maxY;
    return box;
}

string renderInspect(const Photo& photo) {
    const BoundingBox box = boundingBox(photo);
    string boxText = "none";
    if (box.present) {
        boxText = to_string(box.x0) + "," + to_string(box.y0) + "," +
                  to_string(box.x1) + "," + to_string(box.y1);
    }
    return "OK INSPECT " + photo.pid + " w=" + to_string(photo.w) +
           " h=" + to_string(photo.h) + " subject=" +
           to_string(subjectCount(photo)) + " coverage=" +
           to_string(coverageBp(photo)) + " removed=" +
           to_string(removedCount(photo)) + " mean=" + to_string(meanColor(photo)) +
           " p50=" + to_string(percentile(photo, 50)) + " p90=" +
           to_string(percentile(photo, 90)) + " bbox=" + boxText;
}

}  // namespace engine
