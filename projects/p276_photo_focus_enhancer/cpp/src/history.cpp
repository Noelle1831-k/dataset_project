#include "app.hpp"

#include <utility>

using namespace std;

bool push_snapshot(Image &image) {
    if (static_cast<int>(image.history.size()) >= MAX_HISTORY) {
        return false;
    }
    image.history.push_back(image.pixels);
    return true;
}

bool pop_snapshot(Image &image, vector<int> &snapshot) {
    if (image.history.empty()) {
        return false;
    }
    snapshot = std::move(image.history.back());
    image.history.pop_back();
    return true;
}

int history_size(const Image &image) {
    return static_cast<int>(image.history.size());
}

string undo_last(Store &store, const string &ident) {
    Image *image = store.get(ident);
    if (image == nullptr) {
        return "ERR NO_IMAGE";
    }
    vector<int> snapshot;
    if (!pop_snapshot(*image, snapshot)) {
        return "ERR NO_UNDO";
    }
    image->pixels = std::move(snapshot);
    long long total = 0;
    for (int value : image->pixels) {
        total += value;
    }
    return "OK " + ident + " " + to_string(history_size(*image)) + " " + to_string(total);
}
