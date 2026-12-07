#include "app.hpp"

#include <algorithm>
#include <map>

namespace paintpal {
namespace analytics {

struct Bucket {
    long long count;
    long long area;
    long long weight;

    Bucket() : count(0), area(0), weight(0) {}
};

static long long median_size(const std::vector<const Item *> &items) {
    if (items.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        values.push_back(items[i]->size);
    }
    std::sort(values.begin(), values.end());
    std::size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    long long total = static_cast<long long>(values[mid - 1]) + values[mid];
    return total / 2;
}

std::vector<std::string> compute_stats(const Store &state) {
    std::vector<const Item *> items = store::all_items(state);
    long long count = 0;
    long long totalArea = 0;
    long long totalWeight = 0;
    long long opacitySum = 0;
    std::map<int, Bucket> layers;
    std::map<std::string, Bucket> blends;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        const Item &item = *items[i];
        long long area = store::clipped_area(state, item);
        count += 1;
        totalArea += area;
        totalWeight += area * item.opacity;
        opacitySum += item.opacity;
        layers[item.layer].count += 1;
        layers[item.layer].area += area;
        layers[item.layer].weight += area * item.opacity;
        blends[item.blend].count += 1;
        blends[item.blend].area += area;
        blends[item.blend].weight += area * item.opacity;
    }
    long long opacityAvg = count == 0 ? 0 : opacitySum / count;
    int bestLayer = -1;
    long long bestCount = 0;
    for (std::map<int, Bucket>::const_iterator it = layers.begin();
         it != layers.end(); ++it) {
        if (it->second.count > bestCount) {
            bestLayer = it->first;
            bestCount = it->second.count;
        }
    }
    std::vector<std::string> lines;
    lines.push_back("count " + std::to_string(count));
    lines.push_back("area " + std::to_string(totalArea));
    lines.push_back("weight " + std::to_string(totalWeight));
    lines.push_back("opacity_avg " + std::to_string(opacityAvg));
    lines.push_back("size_median " + std::to_string(median_size(items)));
    lines.push_back("layers " + std::to_string(layers.size()));
    for (std::map<int, Bucket>::const_iterator it = layers.begin();
         it != layers.end(); ++it) {
        const Bucket &bucket = it->second;
        lines.push_back("layer " + std::to_string(it->first) + " " +
                        std::to_string(bucket.count) + " " +
                        std::to_string(bucket.area) + " " +
                        std::to_string(bucket.weight));
    }
    lines.push_back("blends " + std::to_string(blends.size()));
    for (std::map<std::string, Bucket>::const_iterator it = blends.begin();
         it != blends.end(); ++it) {
        const Bucket &bucket = it->second;
        lines.push_back("blend " + it->first + " " + std::to_string(bucket.count) +
                        " " + std::to_string(bucket.area) + " " +
                        std::to_string(bucket.weight));
    }
    if (bestLayer < 0) {
        lines.push_back("top_layer NONE 0");
    } else {
        lines.push_back("top_layer " + std::to_string(bestLayer) + " " +
                        std::to_string(bestCount));
    }
    return lines;
}

}
}
