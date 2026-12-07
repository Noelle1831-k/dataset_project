// Predicate selection and stable multi-key result ordering.

#include "common.hpp"

namespace engine {
using namespace std;

bool resolveKey(const string& text, string& key) {
    string lower = text;
    for (char& ch : lower) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    if (lower == "coverage" || lower == "subject" || lower == "removed" ||
        lower == "w" || lower == "h") {
        key = lower;
        return true;
    }
    return false;
}

bool resolveOp(const string& text, string& op) {
    if (text == "<" || text == "<=" || text == ">" || text == ">=" ||
        text == "==") {
        op = text;
        return true;
    }
    return false;
}

bool matches(const Photo& photo, const string& key, const string& op, i64 value) {
    i64 left = 0;
    if (key == "coverage") {
        left = coverageBp(photo);
    } else if (key == "subject") {
        left = subjectCount(photo);
    } else if (key == "removed") {
        left = removedCount(photo);
    } else if (key == "w") {
        left = photo.w;
    } else {
        left = photo.h;
    }
    if (op == "<") {
        return left < value;
    }
    if (op == "<=") {
        return left <= value;
    }
    if (op == ">") {
        return left > value;
    }
    if (op == ">=") {
        return left >= value;
    }
    return left == value;
}

vector<string> filterPhotos(const vector<Photo*>& photos, const string& key,
                            const string& op, i64 value) {
    vector<string> hits;
    for (const Photo* photo : photos) {
        if (matches(*photo, key, op, value)) {
            hits.push_back(photo->pid);
        }
    }
    sort(hits.begin(), hits.end());
    return hits;
}

}  // namespace engine
