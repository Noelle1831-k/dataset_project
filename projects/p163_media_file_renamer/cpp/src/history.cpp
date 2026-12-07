#include "app.hpp"

using namespace std;

int recordSnapshot(History &hist, const vector<Media> &snap) {
    hist.frames.push_back(snap);
    while (static_cast<int>(hist.frames.size()) > hist.limit) {
        hist.frames.erase(hist.frames.begin());
    }
    return static_cast<int>(hist.frames.size());
}

int undoFrames(History &hist, Store &store, int count) {
    if (static_cast<int>(hist.frames.size()) < count) {
        throw Reject{"EMPTY"};
    }
    vector<Media> target;
    for (int i = 0; i < count; ++i) {
        target = hist.frames.back();
        hist.frames.pop_back();
    }
    restoreStore(store, target);
    return static_cast<int>(store.items.size());
}
