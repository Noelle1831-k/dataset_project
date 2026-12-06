#include "app.hpp"

namespace gfx {

long long signedFloorMean(const std::vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    long long total = 0;
    for (std::size_t i = 0; i < values.size(); ++i) {
        total += values[i];
    }
    long long n = static_cast<long long>(values.size());
    if (total < 0) {
        return -(std::abs(total) / n);
    }
    return total / n;
}

long long signedFloorPair(long long a, long long b) {
    long long total = a + b;
    if (total < 0) {
        return -(std::abs(total) / 2);
    }
    return total / 2;
}

long long medianOf(std::vector<long long> values) {
    std::size_t n = values.size();
    if (n == 0) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return signedFloorPair(values[mid - 1], values[mid]);
}

Stats summarize(const Store &store) {
    Stats stats;
    stats.n = 0;
    stats.totalW = 0;
    stats.totalH = 0;
    stats.meanPixels = 0;
    stats.medianPixels = 0;
    stats.maxPixels = 0;
    stats.minPixels = 0;
    stats.meanBright = 0;
    stats.meanContrast = 0;
    std::vector<Layer> layers = store.sortedAll();
    std::vector<long long> pixels;
    std::vector<long long> brights;
    std::vector<long long> contrasts;
    for (std::size_t i = 0; i < layers.size(); ++i) {
        stats.totalW += layers[i].w;
        stats.totalH += layers[i].h;
        pixels.push_back(layers[i].pixels);
        brights.push_back(layers[i].bright);
        contrasts.push_back(layers[i].contrast);
    }
    stats.n = static_cast<long long>(layers.size());
    if (stats.n == 0) {
        return stats;
    }
    stats.maxPixels = pixels[0];
    stats.minPixels = pixels[0];
    for (std::size_t i = 1; i < pixels.size(); ++i) {
        if (pixels[i] > stats.maxPixels) {
            stats.maxPixels = pixels[i];
        }
        if (pixels[i] < stats.minPixels) {
            stats.minPixels = pixels[i];
        }
    }
    stats.meanPixels = signedFloorMean(pixels);
    stats.medianPixels = medianOf(pixels);
    stats.meanBright = signedFloorMean(brights);
    stats.meanContrast = signedFloorMean(contrasts);
    return stats;
}

std::string statsRow(const Store &store) {
    Stats stats = summarize(store);
    std::string out = "STATS " + std::to_string(stats.n) + " " + std::to_string(stats.totalW);
    out += " " + std::to_string(stats.totalH) + " " + std::to_string(stats.meanPixels);
    out += " " + std::to_string(stats.medianPixels) + " " + std::to_string(stats.maxPixels);
    out += " " + std::to_string(stats.minPixels) + " " + std::to_string(stats.meanBright);
    out += " " + std::to_string(stats.meanContrast);
    return out;
}

std::vector<long long> bandCounts(const Store &store) {
    std::vector<long long> out(3, 0);
    std::vector<Layer> items = store.all();
    for (std::size_t i = 0; i < items.size(); ++i) {
        long long pixels = items[i].pixels;
        if (pixels < 1000) {
            out[0] += 1;
        } else if (pixels < 100000) {
            out[1] += 1;
        } else {
            out[2] += 1;
        }
    }
    return out;
}

std::string spreadReport(const Store &store) {
    Stats stats = summarize(store);
    if (stats.n == 0) {
        return "STATS empty";
    }
    long long span = stats.maxPixels - stats.minPixels;
    std::vector<long long> bands = bandCounts(store);
    return "STATS span " + std::to_string(span) + " bands " + std::to_string(bands[0]) + "/" +
           std::to_string(bands[1]) + "/" + std::to_string(bands[2]);
}

}
