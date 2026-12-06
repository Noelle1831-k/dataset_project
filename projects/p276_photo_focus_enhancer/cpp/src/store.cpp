#include "app.hpp"

using namespace std;

Image::Image(const string &name, int width, int height, int value_seed) {
    ident = name;
    w = width;
    h = height;
    seed = value_seed;
    int base = (seed % 256) * 73 + 19;
    for (int y = 0; y < h; y += 1) {
        for (int x = 0; x < w; x += 1) {
            int value = (base + (y * w + x) * 37) % 256;
            pixels.push_back(value);
        }
    }
}

int Image::index(int x, int y) const {
    return y * w + x;
}

Image *Store::get(const string &ident) {
    auto it = images.find(ident);
    if (it == images.end()) {
        return nullptr;
    }
    return &it->second;
}

string Store::create(const string &ident, int w, int h, int seed) {
    if (images.find(ident) != images.end()) {
        return "EXISTS";
    }
    if (static_cast<int>(images.size()) >= MAX_IMAGES) {
        return "CAPACITY";
    }
    images.emplace(ident, Image(ident, w, h, seed));
    return "";
}

vector<string> Store::ids() const {
    vector<string> result;
    for (const auto &entry : images) {
        result.push_back(entry.first);
    }
    return result;
}
