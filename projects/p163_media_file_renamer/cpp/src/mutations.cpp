#include "app.hpp"

#include <set>

using namespace std;

Media buildRecord(const vector<string> &args) {
    requireArity(args, 6);
    if (!validId(args[0])) {
        throw Reject{"ID"};
    }
    if (!validName(args[1])) {
        throw Reject{"NAME"};
    }
    if (!validKind(args[2])) {
        throw Reject{"KIND"};
    }
    Media rec;
    rec.id = args[0];
    rec.name = args[1];
    rec.kind = args[2];
    rec.dur = readInt(args[3], 0, DUR_LIMIT);
    rec.size = readInt(args[4], 0, SIZE_LIMIT);
    rec.date = readInt(args[5], DATE_FLOOR, DATE_CEIL);
    return rec;
}

string addMedia(Store &store, const vector<string> &args) {
    Media rec = buildRecord(args);
    if (findMedia(store, rec.id) != nullptr) {
        throw Reject{"DUP"};
    }
    if (!nameOwner(store, rec.name, string()).empty()) {
        throw Reject{"DUP"};
    }
    insertMedia(store, rec);
    return "OK ADD " + rec.id + " " + to_string(store.items.size());
}

void applyField(Media &rec, const string &field, const string &token) {
    if (field == "name") {
        if (!validName(token)) {
            throw Reject{"NAME"};
        }
        rec.name = token;
    } else if (field == "kind") {
        if (!validKind(token)) {
            throw Reject{"KIND"};
        }
        rec.kind = token;
    } else if (field == "dur") {
        rec.dur = readInt(token, 0, DUR_LIMIT);
    } else if (field == "size") {
        rec.size = readInt(token, 0, SIZE_LIMIT);
    } else {
        rec.date = readInt(token, DATE_FLOOR, DATE_CEIL);
    }
}

string updateMedia(Store &store, const vector<string> &args) {
    requireArity(args, 3);
    const string &id = args[0];
    const string &field = args[1];
    Media *rec = findMedia(store, id);
    if (rec == nullptr) {
        throw Reject{"NOID"};
    }
    if (!validField(field)) {
        throw Reject{"FIELD"};
    }
    Media draft = *rec;
    applyField(draft, field, args[2]);
    if (field == "name" && !nameOwner(store, draft.name, id).empty()) {
        throw Reject{"DUP"};
    }
    *rec = draft;
    return "OK UPD " + id + " " + to_string(store.items.size());
}

string deleteMedia(Store &store, const vector<string> &args) {
    requireArity(args, 1);
    if (!removeMedia(store, args[0])) {
        throw Reject{"NOID"};
    }
    return "OK DEL " + args[0] + " " + to_string(store.items.size());
}

pair<string, string> splitName(const string &name) {
    size_t cut = name.rfind('.');
    if (cut == string::npos || cut == 0) {
        return make_pair(name, string());
    }
    return make_pair(name.substr(0, cut), name.substr(cut));
}

RenamePlan planRename(Store &store, const vector<string> &args) {
    requireArity(args, 5);
    string prefix = decodeOptional(args[0]);
    string suffix = decodeOptional(args[1]);
    if (prefix.size() > 12 || suffix.size() > 12) {
        throw Reject{"RANGE"};
    }
    if (!prefix.empty() && !validWord(prefix, 12)) {
        throw Reject{"ID"};
    }
    if (!suffix.empty() && !validWord(suffix, 12)) {
        throw Reject{"ID"};
    }
    long long start = 0;
    long long step = 0;
    if (!parseInt(args[2], start) || !parseInt(args[3], step)) {
        throw Reject{"ARG"};
    }
    if (start < 0 || start > 100000 || step < 1 || step > 1000) {
        throw Reject{"RANGE"};
    }
    const string &kind = args[4];
    if (kind != "ALL" && !validKind(kind)) {
        throw Reject{"KIND"};
    }
    vector<Media> matches = byKind(store, kind);
    set<string> matchedIds;
    for (size_t i = 0; i < matches.size(); ++i) {
        matchedIds.insert(matches[i].id);
    }
    RenamePlan built;
    built.start = start;
    built.step = step;
    set<string> seen;
    for (size_t pos = 0; pos < matches.size(); ++pos) {
        pair<string, string> split = splitName(matches[pos].name);
        string fresh = prefix + split.first + "_" + to_string(start + static_cast<long long>(pos) * step) + suffix + split.second;
        if (fresh.size() > NAME_LIMIT) {
            throw Reject{"RANGE"};
        }
        string owner = nameOwner(store, fresh, string());
        if (!owner.empty() && matchedIds.find(owner) == matchedIds.end()) {
            throw Reject{"CONFLICT " + fresh};
        }
        if (seen.find(fresh) != seen.end()) {
            throw Reject{"CONFLICT " + fresh};
        }
        seen.insert(fresh);
        built.steps.push_back(make_pair(matches[pos].id, fresh));
    }
    return built;
}

string applyRename(Store &store, const vector<string> &args) {
    RenamePlan built = planRename(store, args);
    for (size_t i = 0; i < built.steps.size(); ++i) {
        Media *rec = findMedia(store, built.steps[i].first);
        rec->name = built.steps[i].second;
    }
    long long last = -1;
    if (!built.steps.empty()) {
        last = built.start + static_cast<long long>(built.steps.size() - 1) * built.step;
    }
    return "OK RENAME " + to_string(built.steps.size()) + " " + to_string(last);
}
