#include "app.hpp"

namespace gfx {

Store::Store() {
    reset();
}

void Store::reset() {
    layers.clear();
    order.clear();
}

std::size_t Store::count() const {
    return order.size();
}

Layer *Store::get(const std::string &ident) {
    std::map<std::string, Layer>::iterator it = layers.find(ident);
    if (it == layers.end()) {
        return 0;
    }
    return &it->second;
}

const Layer *Store::get(const std::string &ident) const {
    std::map<std::string, Layer>::const_iterator it = layers.find(ident);
    if (it == layers.end()) {
        return 0;
    }
    return &it->second;
}

bool Store::has(const std::string &ident) const {
    return layers.find(ident) != layers.end();
}

bool Store::add(const Layer &layer) {
    if (has(layer.id)) {
        return false;
    }
    layers[layer.id] = layer;
    order.push_back(layer.id);
    return true;
}

bool Store::remove(const std::string &ident) {
    if (!has(ident)) {
        return false;
    }
    layers.erase(ident);
    std::vector<std::string> keep;
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (order[i] != ident) {
            keep.push_back(order[i]);
        }
    }
    order = keep;
    return true;
}

std::vector<Layer> Store::all() const {
    std::vector<Layer> out;
    for (std::size_t i = 0; i < order.size(); ++i) {
        std::map<std::string, Layer>::const_iterator it = layers.find(order[i]);
        if (it != layers.end()) {
            out.push_back(it->second);
        }
    }
    return out;
}

std::vector<Layer> Store::sortedAll() const {
    std::vector<Layer> out = all();
    std::sort(out.begin(), out.end(), [](const Layer &a, const Layer &b) {
        return a.id < b.id;
    });
    return out;
}

std::vector<Layer> Store::capture() const {
    return all();
}

void Store::restore(const std::vector<Layer> &frame) {
    reset();
    for (std::size_t i = 0; i < frame.size(); ++i) {
        add(frame[i]);
    }
}

Layer buildLayerRecord(const std::string &ident, long long w, long long h) {
    Layer layer;
    layer.id = ident;
    layer.parent = "-";
    layer.tag = "-";
    layer.shape = "-";
    layer.w = w;
    layer.h = h;
    layer.bright = 0;
    layer.contrast = 0;
    layer.pixels = w * h;
    layer.rev = 1;
    layer.font = 12;
    layer.angle = 0;
    return layer;
}

bool prefixMatch(const std::string &value, const std::string &prefix) {
    if (prefix == "-") {
        return true;
    }
    if (prefix.size() > value.size()) {
        return false;
    }
    for (std::size_t i = 0; i < prefix.size(); ++i) {
        if (value[i] != prefix[i]) {
            return false;
        }
    }
    return true;
}

}
