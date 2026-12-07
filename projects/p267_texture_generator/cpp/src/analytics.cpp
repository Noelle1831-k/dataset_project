#include "app.hpp"

namespace tg {

std::string err(const std::string &code) {
    return "ERR " + code;
}

std::string okLine(const std::string &head, const std::vector<std::string> &parts) {
    std::string text = "OK " + head;
    for (std::size_t i = 0; i < parts.size(); ++i) {
        text += " " + parts[i];
    }
    return text;
}

std::vector<long long> globalStats(const Store &store) {
    std::vector<long long> result(5, 0);
    long long pixels = 0;
    long long total = 0;
    long long acc = 0;
    std::vector<std::string> ids = store.ids();
    for (std::size_t i = 0; i < ids.size(); ++i) {
        const Layer &layer = store.layers.at(ids[i]);
        pixels += static_cast<long long>(layer.pixels.size());
        Totals summary = totals(layer);
        total += summary.total;
        acc = (acc * 131 + checksum(layer)) % MODULUS;
    }
    result[0] = static_cast<long long>(store.count());
    result[1] = pixels;
    result[2] = total;
    result[3] = pixels > 0 ? total / pixels : 0;
    result[4] = acc;
    return result;
}

std::string globalLine(const Store &store) {
    std::vector<long long> values = globalStats(store);
    std::vector<std::string> parts;
    for (std::size_t i = 0; i < values.size(); ++i) {
        parts.push_back(std::to_string(values[i]));
    }
    return okLine("STATS ALL", parts);
}

}
