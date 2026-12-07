#include "app.hpp"

using namespace std;

Image buildImage(const string &ident, int width, int height, int seed) {
    Image image;
    image.ident = ident;
    image.width = width;
    image.height = height;
    image.count = width * height;
    image.pixels.assign(static_cast<size_t>(image.count) * CHANNELS, 0);
    image.lastFilter = "-";
    image.applied = 0;
    for (int idx = 0; idx < image.count; idx += 1) {
        int red = (idx * 37 + seed * 11) % 256;
        int green = (idx * 53 + seed * 17 + 7) % 256;
        int blue = (idx * 97 + seed * 23 + 13) % 256;
        int base = idx * CHANNELS;
        image.pixels[base] = red;
        image.pixels[base + 1] = green;
        image.pixels[base + 2] = blue;
    }
    return image;
}

Snapshot takeSnapshot(const Image &image) {
    Snapshot snap;
    snap.pixels = image.pixels;
    snap.lastFilter = image.lastFilter;
    snap.applied = image.applied;
    return snap;
}

void restoreSnapshot(Image &image, const Snapshot &snap) {
    image.pixels = snap.pixels;
    image.lastFilter = snap.lastFilter;
    image.applied = snap.applied;
}

bool storeHas(const Store &store, const string &ident) {
    return store.items.find(ident) != store.items.end();
}

bool storeFull(const Store &store) {
    return static_cast<int>(store.items.size()) >= MAX_IMAGES;
}

Image *getImage(Store &store, const string &ident) {
    map<string, Image>::iterator it = store.items.find(ident);
    if (it == store.items.end()) {
        return NULL;
    }
    return &it->second;
}

bool addImage(Store &store, const string &ident, int width, int height, int seed) {
    if (storeHas(store, ident) || storeFull(store)) {
        return false;
    }
    store.items[ident] = buildImage(ident, width, height, seed);
    store.history[ident] = vector<Snapshot>();
    return true;
}

vector<string> storeIds(const Store &store) {
    vector<string> ids;
    map<string, Image>::const_iterator it;
    for (it = store.items.begin(); it != store.items.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

vector<Snapshot> *storeStack(Store &store, const string &ident) {
    map<string, vector<Snapshot> >::iterator it = store.history.find(ident);
    if (it == store.history.end()) {
        return NULL;
    }
    return &it->second;
}
