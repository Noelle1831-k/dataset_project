#include "app.hpp"

void histInit(History *hist, int limit) {
    hist->frames.clear();
    hist->limit = limit;
}

void histPush(History *hist, const Store *st, const std::string &kind, const std::string &tag) {
    if ((int)hist->frames.size() >= hist->limit) {
        hist->frames.erase(hist->frames.begin());
    }
    Frame frame;
    frame.clips = st->clips;
    frame.kind = kind;
    frame.tag = tag;
    hist->frames.push_back(frame);
}

std::string histUndo(History *hist, Store *st) {
    if (hist->frames.empty()) {
        return "OK empty";
    }
    Frame frame = hist->frames.back();
    hist->frames.pop_back();
    st->clips = frame.clips;
    st->version += 1;
    return "OK undo " + frame.kind + " " + frame.tag;
}

int histDepth(const History *hist) {
    return (int)hist->frames.size();
}

void histClear(History *hist) {
    hist->frames.clear();
}

int replayForward(Store *st, const std::string &kind, const std::string &tag, std::vector<std::string> *log) {
    if (kind == "DEL") {
        storeRemove(st, tag);
    }
    log->push_back(kind + ":" + tag);
    return (int)log->size();
}

int trimHistory(History *hist, int keep) {
    int dropped = 0;
    while ((int)hist->frames.size() > keep) {
        hist->frames.erase(hist->frames.begin());
        dropped += 1;
    }
    return dropped;
}
