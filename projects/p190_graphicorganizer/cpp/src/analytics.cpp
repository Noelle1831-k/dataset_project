#include "app.hpp"

Stats computeStats(const Store &store) {
    Stats summary;
    std::vector<Item> items = store.ordered();
    if (items.empty()) {
        summary.count = 0;
        summary.total = 0;
        summary.mean = 0;
        summary.minx = 0;
        summary.miny = 0;
        summary.maxx = 0;
        summary.maxy = 0;
        return summary;
    }
    summary.count = static_cast<long long>(items.size());
    summary.total = 0;
    summary.minx = items[0].x;
    summary.miny = items[0].y;
    summary.maxx = items[0].x + items[0].w;
    summary.maxy = items[0].y + items[0].h;
    for (std::size_t index = 0; index < items.size(); index += 1) {
        const Item &item = items[index];
        summary.total += item.w * item.h;
        if (item.x < summary.minx) {
            summary.minx = item.x;
        }
        if (item.y < summary.miny) {
            summary.miny = item.y;
        }
        long long right = item.x + item.w;
        long long bottom = item.y + item.h;
        if (right > summary.maxx) {
            summary.maxx = right;
        }
        if (bottom > summary.maxy) {
            summary.maxy = bottom;
        }
    }
    summary.mean = summary.total / summary.count;
    summary.layers = store.layers();
    return summary;
}

long long intersectionArea(const Item &first, const Item &second) {
    long long left = std::max(first.x, second.x);
    long long right = std::min(first.x + first.w, second.x + second.w);
    long long top = std::max(first.y, second.y);
    long long bottom = std::min(first.y + first.h, second.y + second.h);
    long long width = right - left;
    long long height = bottom - top;
    if (width <= 0 || height <= 0) {
        return 0;
    }
    return width * height;
}

Overlap computeOverlap(const Store &store) {
    Overlap result;
    result.pairs = 0;
    result.total = 0;
    result.maximum = 0;
    result.has_best = false;
    std::vector<Item> items = store.ordered();
    for (std::size_t first = 0; first < items.size(); first += 1) {
        for (std::size_t second = first + 1; second < items.size(); second += 1) {
            long long area = intersectionArea(items[first], items[second]);
            if (area <= 0) {
                continue;
            }
            result.pairs += 1;
            result.total += area;
            std::string left = items[first].id < items[second].id
                                   ? items[first].id : items[second].id;
            std::string right = items[first].id < items[second].id
                                    ? items[second].id : items[first].id;
            bool take = area > result.maximum;
            if (!take && area == result.maximum) {
                if (!result.has_best) {
                    take = true;
                } else if (left < result.first ||
                           (left == result.first && right < result.second)) {
                    take = true;
                }
            }
            if (take) {
                result.maximum = area;
                result.first = left;
                result.second = right;
                result.has_best = true;
            }
        }
    }
    return result;
}
