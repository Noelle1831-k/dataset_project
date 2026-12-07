#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool matchesNote(const Note &note, const Request &request) {
    auto has = [&](const string &key, const string &value) {
        auto found = request.fields.find(key);
        return found == request.fields.end() || found->second == value;
    };
    return has("lang", note.lang) && has("status", note.status)
        && has("topic", note.topic) && has("tag", note.tag);
}

vector<Note> orderedNotes(const vector<Note> &notes, const string &sortKey,
                          const string &order) {
    vector<Note> result = notes;
    sort(result.begin(), result.end(), [&](const Note &left, const Note &right) {
        int comparison = 0;
        if (sortKey == "title") {
            if (left.title < right.title) comparison = -1;
            else if (left.title > right.title) comparison = 1;
        } else if (sortKey == "score") {
            if (left.score < right.score) comparison = -1;
            else if (left.score > right.score) comparison = 1;
        } else if (sortKey == "rev") {
            if (left.rev < right.rev) comparison = -1;
            else if (left.rev > right.rev) comparison = 1;
        } else {
            if (left.id < right.id) comparison = -1;
            else if (left.id > right.id) comparison = 1;
        }
        if (comparison == 0) return left.id < right.id;
        return order == "desc" ? comparison > 0 : comparison < 0;
    });
    return result;
}
}  // namespace

Reply engine::applyFilter(const Registry &registry, const Request &request) {
    static const set<string> allowed = {
        "lang", "status", "topic", "tag", "min_score", "max_score",
        "sort", "order", "limit"};
    if (!checkKeys(request, allowed)) return failureReply(Status::BadArg);
    Status failure = Status::BadArg;
    string scratch;
    for (const string &key : {"lang", "status", "topic", "tag"}) {
        if (request.fields.count(key) != 0
            && !textField(request, key, false, "", scratch, failure)) {
            return failureReply(failure);
        }
    }
    if (request.fields.count("lang") != 0 && !isLang(request.fields.at("lang"))) {
        return failureReply(Status::BadArg);
    }
    if (request.fields.count("status") != 0 && !isStatus(request.fields.at("status"))) {
        return failureReply(Status::BadArg);
    }
    i64 low = 0, high = 100, limit = 100;
    if (!intField(request, "min_score", 0, 100, false, 0, low, failure)) return failureReply(failure);
    if (!intField(request, "max_score", 0, 100, false, 100, high, failure)) return failureReply(failure);
    if (!intField(request, "limit", 1, 100, false, 100, limit, failure)) return failureReply(failure);
    if (low > high) return failureReply(Status::Range);
    string sortKey = request.fields.count("sort") != 0 ? request.fields.at("sort") : "score";
    string order = request.fields.count("order") != 0 ? request.fields.at("order") : "desc";
    static const set<string> sorts = {"id", "title", "score", "rev"};
    if (sorts.count(sortKey) == 0 || (order != "asc" && order != "desc")) {
        return failureReply(Status::BadArg);
    }
    vector<Note> selected;
    for (const Note &note : registry.allNotes()) {
        if (matchesNote(note, request) && low <= note.score && note.score <= high) {
            selected.push_back(note);
        }
    }
    size_t total = selected.size();
    vector<Note> shown = orderedNotes(selected, sortKey, order);
    size_t shownCount = min(shown.size(), static_cast<size_t>(limit));
    vector<string> lines = {
        "RESULT count=" + to_string(shownCount) + " total=" + to_string(total)};
    for (size_t index = 0; index < shownCount; ++index) {
        lines.push_back(noteLine(shown[index]));
    }
    return successReply(lines);
}

Reply engine::leaderboard(const Registry &registry, const Request &request) {
    static const set<string> allowed = {"n", "lang", "topic", "status"};
    if (!checkKeys(request, allowed)) return failureReply(Status::BadArg);
    i64 count = 5;
    Status failure = Status::BadArg;
    if (!intField(request, "n", 1, 20, false, 5, count, failure)) return failureReply(failure);
    string scratch;
    for (const string &key : {"lang", "status", "topic"}) {
        if (request.fields.count(key) != 0
            && !textField(request, key, false, "", scratch, failure)) {
            return failureReply(failure);
        }
    }
    if (request.fields.count("lang") != 0 && !isLang(request.fields.at("lang"))) {
        return failureReply(Status::BadArg);
    }
    if (request.fields.count("status") != 0 && !isStatus(request.fields.at("status"))) {
        return failureReply(Status::BadArg);
    }
    vector<Note> selected;
    for (const Note &note : registry.allNotes()) {
        if (matchesNote(note, request)) selected.push_back(note);
    }
    vector<Note> ranked = orderedNotes(selected, "score", "desc");
    vector<string> lines;
    size_t limit = min(ranked.size(), static_cast<size_t>(count));
    for (size_t index = 0; index < limit; ++index) {
        const Note &note = ranked[index];
        lines.push_back("RANK pos=" + to_string(index + 1)
                        + " id=" + to_string(note.id)
                        + " score=" + to_string(note.score)
                        + " title=" + note.title + " lang=" + note.lang);
    }
    lines.push_back("TOTAL n=" + to_string(selected.size()));
    return successReply(lines);
}
