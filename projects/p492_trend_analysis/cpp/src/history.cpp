#include "app.hpp"

void hist_push(History &hist, const Frame &frame) {
    hist.frames.push_back(frame);
    if (hist.frames.size() > 4096) {
        hist.frames.erase(hist.frames.begin());
    }
}

long long hist_depth(History &hist) {
    return static_cast<long long>(hist.frames.size());
}

bool hist_empty(History &hist) {
    return hist.frames.empty();
}

bool hist_pop(History &hist, Frame *out) {
    if (hist.frames.empty()) {
        return false;
    }
    *out = hist.frames.back();
    hist.frames.pop_back();
    return true;
}

std::string apply_inverse(Store &store, const Frame &frame) {
    const std::string &kind = frame.kind;
    const std::string &aid = frame.id;
    if (kind == "ADD") {
        store_remove(store, aid);
        return "OK ADD-" + aid;
    }
    if (kind == "DEL") {
        store_restore(store, frame.before);
        return "OK DEL-" + aid;
    }
    if (kind == "UPD") {
        Item *current = store_get(store, aid);
        if (current == nullptr) {
            store_restore(store, frame.before);
        } else if (frame.has_before) {
            current->score = frame.before.score;
            current->sent = frame.before.sent;
        }
        return "OK UPD-" + aid;
    }
    if (kind == "VIEW") {
        Item *current = store_get(store, aid);
        if (current == nullptr) {
            store_restore(store, frame.before);
        } else if (frame.has_before) {
            current->views = frame.before.views;
        }
        return "OK VIEW-" + aid;
    }
    return "ERR ARGS";
}

std::string undo_cmd(Store &store, History &hist) {
    if (hist_empty(hist)) {
        return "ERR EMPTY";
    }
    Frame frame;
    bool popped = hist_pop(hist, &frame);
    if (!popped) {
        return "ERR EMPTY";
    }
    apply_inverse(store, frame);
    return "OK UNDO " + std::to_string(hist_depth(hist));
}
