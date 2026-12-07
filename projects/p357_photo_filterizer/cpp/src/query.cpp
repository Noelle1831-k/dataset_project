#include "app.hpp"

using namespace std;

vector<string> selectedIds(const Store &store, const string &filterName, bool useFilter) {
    vector<string> ids = storeIds(store);
    if (!useFilter) {
        return ids;
    }
    vector<string> picked;
    for (size_t idx = 0; idx < ids.size(); idx += 1) {
        map<string, Image>::const_iterator it = store.items.find(ids[idx]);
        if (it == store.items.end()) {
            continue;
        }
        if (it->second.lastFilter == filterName) {
            picked.push_back(ids[idx]);
        }
    }
    return picked;
}

int histogramCount(const Image &image, int bucket) {
    int count = 0;
    for (int idx = 0; idx < image.count; idx += 1) {
        int base = idx * CHANNELS;
        int tone = luma(image.pixels[base], image.pixels[base + 1], image.pixels[base + 2]);
        if (tone / BUCKET_WIDTH == bucket) {
            count += 1;
        }
    }
    return count;
}
