#include "app.hpp"

string addFrame(Store &store, History &history, const string &fid, const string &name, const string &category, int width, int height, int rating) {
    if (!isLowerIdent(fid) || !isLowerIdent(name)) {
        return fail("SYNTAX");
    }
    if (!isLowerIdent(category)) {
        return fail("SYNTAX");
    }
    if (getFrame(store, fid) != NULL) {
        return fail("DUP_ID");
    }
    Category *cat = getCategory(store, category);
    if (cat == NULL) {
        return fail("NO_CAT");
    }
    Frame frame(fid, name, category, width, height, rating);
    if (!putFrame(store, frame)) {
        return fail("CAPACITY");
    }
    historyRecord(history, "FRAME", fid, "-", 0);
    return "OK FRAME " + fid;
}

string addCategory(Store &store, History &history, const string &name, const string &theme) {
    if (!isLowerIdent(name) || !isLowerIdent(theme)) {
        return fail("SYNTAX");
    }
    if (getCategory(store, name) != NULL) {
        return fail("DUP_CAT");
    }
    Category category(name, theme);
    if (!putCategory(store, category)) {
        return fail("CAPACITY");
    }
    historyRecord(history, "CATEGORY", name, theme, 0);
    return "OK CATEGORY " + name;
}

string addTag(Store &store, History &history, const string &fid, const string &tag) {
    if (!isLowerIdent(fid) || !isLowerIdent(tag)) {
        return fail("SYNTAX");
    }
    Frame *frame = getFrame(store, fid);
    if (frame == NULL) {
        return fail("NO_FRAME");
    }
    if (frame->hasTag(tag)) {
        return "TAG EXISTS " + fid + " " + tag;
    }
    frame->addTag(tag);
    store.tagsTotal += 1;
    historyRecord(history, "TAG", fid, tag, 0);
    return "TAG " + fid + " " + tag;
}

string updateRating(Store &store, History &history, const string &fid, int rating) {
    if (!isLowerIdent(fid)) {
        return fail("SYNTAX");
    }
    Frame *frame = getFrame(store, fid);
    if (frame == NULL) {
        return fail("NO_FRAME");
    }
    int old = frame->rating;
    frame->rating = rating;
    char buffer[24];
    std::snprintf(buffer, sizeof(buffer), "%d", old);
    historyRecord(history, "UPDATE", fid, string(buffer), rating);
    std::snprintf(buffer, sizeof(buffer), "%d", rating);
    return "UPDATED " + fid + " " + string(buffer);
}

string deleteFrame(Store &store, History &history, const string &fid) {
    if (!isLowerIdent(fid)) {
        return fail("SYNTAX");
    }
    Frame removed;
    if (!removeFrame(store, fid, removed)) {
        return fail("NO_FRAME");
    }
    char buffer[24];
    std::snprintf(buffer, sizeof(buffer), "%d", removed.rating);
    int index = historyRecord(history, "DELETE", fid, string(buffer), (long long)removed.tags.size());
    historyAttachFrame(history, index, removed);
    return "DELETED " + fid;
}

string applyFrame(Store &store, History &history, const string &photo, const string &fid) {
    if (!isLowerIdent(photo) || !isLowerIdent(fid)) {
        return fail("SYNTAX");
    }
    Frame *frame = getFrame(store, fid);
    if (frame == NULL) {
        return fail("NO_FRAME");
    }
    bool hasPrev = false;
    string previous;
    map<string, string>::iterator it = store.photos.find(photo);
    if (it != store.photos.end()) {
        hasPrev = true;
        previous = it->second;
    }
    store.photos[photo] = fid;
    store.applied += 1;
    int index = historyRecord(history, "APPLY", photo, fid, 0);
    historyAttachPrev(history, index, hasPrev, previous);
    return "APPLIED " + photo + " " + fid;
}

string undoLast(Store &store, History &history) {
    Entry entry;
    if (!historyPop(history, entry)) {
        return fail("NO_HISTORY");
    }
    string kind = entry.kind;
    string a = entry.a;
    if (kind == "FRAME") {
        Frame discarded;
        removeFrame(store, a, discarded);
    } else if (kind == "CATEGORY") {
        Category discarded;
        removeCategory(store, a, discarded);
    } else if (kind == "TAG") {
        Frame *frame = getFrame(store, a);
        if (frame != NULL && frame->dropTag(entry.b)) {
            store.tagsTotal -= 1;
        }
    } else if (kind == "UPDATE") {
        Frame *frame = getFrame(store, a);
        if (frame != NULL) {
            frame->rating = std::atoi(entry.b.c_str());
        }
    } else if (kind == "DELETE") {
        if (entry.hasSnap && getFrame(store, entry.snapFrame.fid) == NULL) {
            putFrame(store, entry.snapFrame);
            store.tagsTotal += (long long)entry.snapFrame.tags.size();
        }
    } else if (kind == "APPLY") {
        if (store.applied > 0) {
            store.applied -= 1;
        }
        if (!entry.hasPrev) {
            store.photos.erase(a);
        } else {
            store.photos[a] = entry.prevPhoto;
        }
    } else {
        return fail("NO_HISTORY");
    }
    return "UNDO OK " + kind;
}
