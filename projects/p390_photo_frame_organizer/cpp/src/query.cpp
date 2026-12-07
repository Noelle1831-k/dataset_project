#include "app.hpp"

bool frameMatches(const Frame &frame, const string &category, int minRating, const string &tag) {
    if (category != "*" && frame.category != category) {
        return false;
    }
    if (frame.rating < minRating) {
        return false;
    }
    if (tag != "-" && !frame.hasTag(tag)) {
        return false;
    }
    return true;
}

static void frameLine(const Frame &frame, vector<string> &lines, const string &prefix) {
    char rateBuffer[24];
    std::snprintf(rateBuffer, sizeof(rateBuffer), "%d", frame.rating);
    lines.push_back(prefix + frame.fid + " " + frame.name + " " + frame.category + " " + string(rateBuffer));
}

void searchFrames(Store &store, const string &category, int minRating, const string &tag, string &head, vector<string> &lines) {
    lines.clear();
    if (category != "*" && !isLowerIdent(category)) {
        head = fail("SYNTAX");
        return;
    }
    if (tag != "-" && !isLowerIdent(tag)) {
        head = fail("SYNTAX");
        return;
    }
    vector<Frame *> frames;
    allFrames(store, frames);
    vector<Frame *> hits;
    for (size_t i = 0; i < frames.size(); i += 1) {
        if (frameMatches(*frames[i], category, minRating, tag)) {
            hits.push_back(frames[i]);
        }
    }
    for (size_t i = 0; i < hits.size(); i += 1) {
        size_t best = i;
        for (size_t j = i + 1; j < hits.size(); j += 1) {
            if (frameCompare(hits[j], hits[best]) < 0) {
                best = j;
            }
        }
        if (best != i) {
            Frame *tmp = hits[i];
            hits[i] = hits[best];
            hits[best] = tmp;
        }
    }
    for (size_t i = 0; i < hits.size(); i += 1) {
        frameLine(*hits[i], lines, "FRAME ");
    }
    char countBuffer[24];
    std::snprintf(countBuffer, sizeof(countBuffer), "%d", (int)hits.size());
    head = "FOUND " + string(countBuffer);
}

void listCategory(Store &store, const string &category, string &head, vector<string> &lines) {
    lines.clear();
    if (!isLowerIdent(category)) {
        head = fail("SYNTAX");
        return;
    }
    vector<Frame *> frames;
    allFrames(store, frames);
    vector<Frame *> hits;
    for (size_t i = 0; i < frames.size(); i += 1) {
        if (frames[i]->category == category) {
            hits.push_back(frames[i]);
        }
    }
    for (size_t i = 0; i < hits.size(); i += 1) {
        size_t best = i;
        for (size_t j = i + 1; j < hits.size(); j += 1) {
            if (frameCompare(hits[j], hits[best]) < 0) {
                best = j;
            }
        }
        if (best != i) {
            Frame *tmp = hits[i];
            hits[i] = hits[best];
            hits[best] = tmp;
        }
    }
    for (size_t i = 0; i < hits.size(); i += 1) {
        char rateBuffer[24];
        std::snprintf(rateBuffer, sizeof(rateBuffer), "%d", hits[i]->rating);
        lines.push_back("CAT " + category + " " + hits[i]->fid + " " + string(rateBuffer));
    }
    char countBuffer[24];
    std::snprintf(countBuffer, sizeof(countBuffer), "%d", (int)hits.size());
    head = "CATLIST " + string(countBuffer);
}

void scanTag(Store &store, const string &tag, string &head, vector<string> &lines) {
    lines.clear();
    if (!isLowerIdent(tag)) {
        head = fail("SYNTAX");
        return;
    }
    vector<Frame *> frames;
    allFrames(store, frames);
    vector<string> ids;
    for (size_t i = 0; i < frames.size(); i += 1) {
        if (frames[i]->hasTag(tag)) {
            ids.push_back(frames[i]->fid);
        }
    }
    for (size_t i = 0; i < ids.size(); i += 1) {
        size_t best = i;
        for (size_t j = i + 1; j < ids.size(); j += 1) {
            if (ids[j] < ids[best]) {
                best = j;
            }
        }
        if (best != i) {
            string tmp = ids[i];
            ids[i] = ids[best];
            ids[best] = tmp;
        }
    }
    for (size_t i = 0; i < ids.size(); i += 1) {
        lines.push_back("TAGGED " + tag + " " + ids[i]);
    }
    char countBuffer[24];
    std::snprintf(countBuffer, sizeof(countBuffer), "%d", (int)ids.size());
    head = "TAGSCAN " + string(countBuffer);
}

string photoLookup(Store &store, const string &photo) {
    if (!isLowerIdent(photo)) {
        return fail("SYNTAX");
    }
    map<string, string>::iterator it = store.photos.find(photo);
    if (it != store.photos.end()) {
        return "PHOTO " + photo + " " + it->second;
    }
    return fail("NO_PHOTO");
}
