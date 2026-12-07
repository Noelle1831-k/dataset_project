#include "app.hpp"

namespace tg {

Layer::Layer() : w(0), h(0), seed(0) {}

Layer::Layer(const std::string &lid, int width, int height, int sd)
    : id(lid), w(width), h(height), seed(sd), pixels(static_cast<std::size_t>(width) * height, 0) {}

Layer Layer::clone() const {
    Layer copy(id, w, h, seed);
    copy.pixels = pixels;
    return copy;
}

int Layer::get(int x, int y) const {
    return pixels[static_cast<std::size_t>(y) * w + x];
}

void Layer::put(int x, int y, int value) {
    pixels[static_cast<std::size_t>(y) * w + x] = value;
}

bool Store::has(const std::string &id) const {
    return layers.find(id) != layers.end();
}

Layer *Store::get(const std::string &id) {
    std::map<std::string, Layer>::iterator it = layers.find(id);
    if (it == layers.end()) {
        return NULL;
    }
    return &it->second;
}

void Store::add(const Layer &layer) {
    layers[layer.id] = layer;
    order.push_back(layer.id);
}

void Store::remove(const std::string &id) {
    layers.erase(id);
    std::vector<std::string>::iterator it = std::find(order.begin(), order.end(), id);
    if (it != order.end()) {
        order.erase(it);
    }
}

int Store::count() const {
    return static_cast<int>(order.size());
}

std::vector<std::string> Store::ids() const {
    return order;
}

int checksum(const Layer &layer) {
    int acc = 0;
    for (std::size_t i = 0; i < layer.pixels.size(); ++i) {
        acc = static_cast<int>((static_cast<long long>(acc) * 131 + layer.pixels[i] + static_cast<long long>(i)) % MODULUS);
    }
    return acc;
}

Totals totals(const Layer &layer) {
    Totals result;
    result.low = 255;
    result.high = 0;
    result.total = 0;
    for (std::size_t i = 0; i < layer.pixels.size(); ++i) {
        int value = layer.pixels[i];
        if (value < result.low) {
            result.low = value;
        }
        if (value > result.high) {
            result.high = value;
        }
        result.total += value;
    }
    return result;
}

int distinctCount(const Layer &layer) {
    bool seen[256];
    std::memset(seen, 0, sizeof(seen));
    for (std::size_t i = 0; i < layer.pixels.size(); ++i) {
        seen[layer.pixels[i]] = true;
    }
    int count = 0;
    for (int value = 0; value < 256; ++value) {
        if (seen[value]) {
            count += 1;
        }
    }
    return count;
}

}
