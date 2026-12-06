#include "app.hpp"

namespace gfx {

std::vector<Layer> selectLayers(const Store &store, const std::string &tag, const std::string &prefix) {
    std::vector<Layer> out;
    std::vector<Layer> items = store.sortedAll();
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (tag != "-" && items[i].tag != tag) {
            continue;
        }
        if (!prefixMatch(items[i].id, prefix)) {
            continue;
        }
        out.push_back(items[i]);
    }
    return out;
}

std::vector<Layer> selectByArea(const Store &store, long long minArea, long long maxArea) {
    std::vector<Layer> out;
    std::vector<Layer> items = store.sortedAll();
    for (std::size_t i = 0; i < items.size(); ++i) {
        long long area = items[i].w * items[i].h;
        if (area < minArea) {
            continue;
        }
        if (area > maxArea) {
            continue;
        }
        out.push_back(items[i]);
    }
    return out;
}

std::vector<Layer> selectFlagged(const Store &store, long long minRev, long long &scanned) {
    std::vector<Layer> out;
    std::vector<Layer> items = store.all();
    scanned = 0;
    for (std::size_t i = 0; i < items.size(); ++i) {
        scanned += 1;
        if (items[i].rev < minRev) {
            continue;
        }
        out.push_back(items[i]);
    }
    return out;
}

std::string rowFields(const Layer &layer) {
    return layer.id + " " + std::to_string(layer.w) + " " + std::to_string(layer.h) + " " +
           std::to_string(layer.pixels) + " " + std::to_string(layer.rev) + " " + layer.tag;
}

std::string fullFields(const Layer &layer) {
    std::string out = layer.id + " " + std::to_string(layer.w) + " " + std::to_string(layer.h);
    out += " " + std::to_string(layer.bright) + " " + std::to_string(layer.contrast);
    out += " " + std::to_string(layer.pixels) + " " + std::to_string(layer.rev);
    out += " " + layer.parent + " " + layer.tag + " " + std::to_string(layer.font);
    out += " " + layer.shape + " " + std::to_string(layer.angle);
    return out;
}

long long findDuplicates(const Store &store) {
    std::map<std::string, std::string> seen;
    long long dup = 0;
    std::vector<Layer> items = store.all();
    for (std::size_t i = 0; i < items.size(); ++i) {
        std::string key = std::to_string(items[i].w) + "|" + std::to_string(items[i].h) + "|" + items[i].tag;
        if (seen.find(key) != seen.end()) {
            dup += 1;
        } else {
            seen[key] = items[i].id;
        }
    }
    return dup;
}

}
