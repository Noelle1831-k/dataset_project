#include "app.hpp"

Frame::Frame() {
    width = 0;
    height = 0;
    rating = 0;
}

Frame::Frame(const string &id, const string &nm, const string &cat, int w, int h, int r) {
    fid = id;
    name = nm;
    category = cat;
    width = w;
    height = h;
    rating = r;
}

bool Frame::hasTag(const string &tag) const {
    for (size_t i = 0; i < tags.size(); i += 1) {
        if (tags[i] == tag) {
            return true;
        }
    }
    return false;
}

bool Frame::addTag(const string &tag) {
    if (hasTag(tag)) {
        return false;
    }
    tags.push_back(tag);
    return true;
}

bool Frame::dropTag(const string &tag) {
    if (!hasTag(tag)) {
        return false;
    }
    vector<string> kept;
    for (size_t i = 0; i < tags.size(); i += 1) {
        if (tags[i] != tag) {
            kept.push_back(tags[i]);
        }
    }
    tags = kept;
    return true;
}

Category::Category() {
    frames = 0;
}

Category::Category(const string &nm, const string &th) {
    name = nm;
    theme = th;
    frames = 0;
}

Entry::Entry() {
    seq = 0;
    num = 0;
    hasSnap = false;
    hasPrev = false;
}

History::History() {
    seq = 0;
}

Store::Store() {
    tagsTotal = 0;
    applied = 0;
}

Frame *getFrame(Store &store, const string &fid) {
    map<string, Frame>::iterator it = store.frames.find(fid);
    if (it == store.frames.end()) {
        return NULL;
    }
    return &it->second;
}

Category *getCategory(Store &store, const string &name) {
    map<string, Category>::iterator it = store.categories.find(name);
    if (it == store.categories.end()) {
        return NULL;
    }
    return &it->second;
}

bool putFrame(Store &store, const Frame &frame) {
    if (store.frames.find(frame.fid) != store.frames.end()) {
        return false;
    }
    if ((int)store.order.size() >= MAX_FRAMES) {
        return false;
    }
    store.frames[frame.fid] = frame;
    store.order.push_back(frame.fid);
    Category *cat = getCategory(store, frame.category);
    if (cat != NULL) {
        cat->frames += 1;
    }
    return true;
}

bool removeFrame(Store &store, const string &fid, Frame &out) {
    map<string, Frame>::iterator it = store.frames.find(fid);
    if (it == store.frames.end()) {
        return false;
    }
    out = it->second;
    store.frames.erase(it);
    vector<string> kept;
    for (size_t i = 0; i < store.order.size(); i += 1) {
        if (store.order[i] != fid) {
            kept.push_back(store.order[i]);
        }
    }
    store.order = kept;
    Category *cat = getCategory(store, out.category);
    if (cat != NULL && cat->frames > 0) {
        cat->frames -= 1;
    }
    store.tagsTotal -= (long long)out.tags.size();
    return true;
}

bool putCategory(Store &store, const Category &category) {
    if (store.categories.find(category.name) != store.categories.end()) {
        return false;
    }
    if ((int)store.catOrder.size() >= MAX_CATS) {
        return false;
    }
    store.categories[category.name] = category;
    store.catOrder.push_back(category.name);
    return true;
}

bool removeCategory(Store &store, const string &name, Category &out) {
    map<string, Category>::iterator it = store.categories.find(name);
    if (it == store.categories.end()) {
        return false;
    }
    out = it->second;
    store.categories.erase(it);
    vector<string> kept;
    for (size_t i = 0; i < store.catOrder.size(); i += 1) {
        if (store.catOrder[i] != name) {
            kept.push_back(store.catOrder[i]);
        }
    }
    store.catOrder = kept;
    return true;
}

void allFrames(Store &store, vector<Frame *> &out) {
    out.clear();
    for (size_t i = 0; i < store.order.size(); i += 1) {
        Frame *frame = getFrame(store, store.order[i]);
        if (frame != NULL) {
            out.push_back(frame);
        }
    }
}
