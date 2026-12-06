#include "app.hpp"

Metrics scan_layer(const Layer &layer) {
    Metrics metrics;
    metrics.count = static_cast<int>(layer.pixels.size());
    if (metrics.count == 0) {
        metrics.low = 0;
        metrics.high = 0;
        metrics.total = 0;
        metrics.ink = 0;
        return metrics;
    }
    metrics.low = layer.pixels[0];
    metrics.high = layer.pixels[0];
    metrics.total = 0;
    metrics.ink = 0;
    int index = 0;
    while (index < metrics.count) {
        int value = layer.pixels[index];
        if (value < metrics.low) {
            metrics.low = value;
        } else if (value > metrics.high) {
            metrics.high = value;
        }
        metrics.total += value;
        if (value > INK_LEVEL) {
            metrics.ink += 1;
        }
        index += 1;
    }
    return metrics;
}

std::vector<int> sorted_values(const Layer &layer) {
    std::vector<int> values = layer.pixels;
    std::sort(values.begin(), values.end());
    return values;
}

int ink_bps(const Metrics &metrics) {
    if (metrics.count == 0) {
        return 0;
    }
    return metrics.ink * 10000 / metrics.count;
}

std::string layer_header(const Layer &layer) {
    return "LAYER " + layer.lid + " " + std::to_string(layer.w) + " " + std::to_string(layer.h) + " " + layer.palette;
}

bool compare_id(const std::string &a, const std::string &b) {
    return a < b;
}

std::vector<Layer> collect_layers(const Store &store, bool keep_all) {
    std::vector<Layer> entries;
    std::map<std::string, Layer>::const_iterator walker = store.layers.begin();
    while (walker != store.layers.end()) {
        const Layer &layer = walker->second;
        if (keep_all || layer.edits > 0) {
            entries.push_back(layer);
        }
        ++walker;
    }
    std::sort(entries.begin(), entries.end(), [](const Layer &a, const Layer &b) {
        return compare_id(a.lid, b.lid);
    });
    return entries;
}
