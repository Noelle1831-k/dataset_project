#include "app.hpp"

namespace gfx {

long long scoreOf(const Layer &layer) {
    long long weight = 100 - (layer.bright < 0 ? -layer.bright : layer.bright);
    if (weight < 0) {
        weight = 0;
    }
    long long base = layer.pixels * weight;
    return base + layer.contrast * 7;
}

bool rankLess(const Layer &a, const Layer &b) {
    long long sa = scoreOf(a);
    long long sb = scoreOf(b);
    if (sa != sb) {
        return sa > sb;
    }
    if (a.pixels != b.pixels) {
        return a.pixels > b.pixels;
    }
    return a.id < b.id;
}

std::vector<Layer> topK(const Store &store, long long k) {
    std::vector<Layer> out;
    if (k <= 0) {
        return out;
    }
    std::vector<Layer> ranked = store.all();
    std::sort(ranked.begin(), ranked.end(), rankLess);
    long long idx = 0;
    while (idx < static_cast<long long>(ranked.size()) && idx < k) {
        out.push_back(ranked[static_cast<std::size_t>(idx)]);
        idx += 1;
    }
    return out;
}

std::string rankRow(const Layer &layer) {
    return layer.id + " " + std::to_string(scoreOf(layer)) + " " + std::to_string(layer.pixels);
}

}
