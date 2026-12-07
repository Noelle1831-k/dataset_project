#include "app.hpp"

#include <algorithm>

bool parse_region(const std::vector<std::string> &tokens, Region &region,
                  std::string &error) {
    if (!count_args(tokens, 5)) {
        error = "SYNTAX";
        return false;
    }
    int values[4] = {0, 0, 0, 0};
    for (int index = 1; index < 5; ++index) {
        if (!parse_bounded(tokens[index], -COORD_LIMIT, COORD_LIMIT,
                           values[index - 1])) {
            error = "ARG";
            return false;
        }
    }
    if (values[0] > values[2] || values[1] > values[3]) {
        error = "RANGE";
        return false;
    }
    region.x0 = values[0];
    region.y0 = values[1];
    region.x1 = values[2];
    region.y1 = values[3];
    return true;
}

bool intersects(const Frame &frame, const Region &region) {
    if (frame.x >= region.x1 || frame.x + frame.w <= region.x0) {
        return false;
    }
    if (frame.y >= region.y1 || frame.y + frame.h <= region.y0) {
        return false;
    }
    return true;
}

std::vector<std::string> range_scan(Store &store, const Region &region) {
    std::vector<std::string> hits;
    std::vector<Frame> &frames = store.all();
    std::size_t index = 0;
    while (index < frames.size()) {
        if (intersects(frames[index], region)) {
            hits.push_back(frames[index].fid);
        }
        ++index;
    }
    std::sort(hits.begin(), hits.end());
    return hits;
}
