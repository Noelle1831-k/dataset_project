#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool Registry::has(const std::string &sid) const { return items_.count(sid) > 0; }

bool Registry::fetch(const std::string &sid, Snippet &out) const {
    auto found = items_.find(sid);
    if (found == items_.end()) {
        return false;
    }
    out = found->second;
    return true;
}

int Registry::count() const { return static_cast<int>(items_.size()); }

void Registry::release(const std::string &lang) {
    auto found = langs_.find(lang);
    if (found == langs_.end()) {
        return;
    }
    found->second -= 1;
    if (found->second <= 0) {
        langs_.erase(found);
    }
}

void Registry::put(const Snippet &snippet) {
    auto previous = items_.find(snippet.sid);
    if (previous != items_.end()) {
        release(previous->second.lang);
    }
    items_[snippet.sid] = snippet;
    langs_[snippet.lang] += 1;
}

bool Registry::remove(const std::string &sid) {
    auto found = items_.find(sid);
    if (found == items_.end()) {
        return false;
    }
    release(found->second.lang);
    items_.erase(found);
    return true;
}

std::vector<Snippet> Registry::records() const {
    vector<Snippet> rows;
    rows.reserve(items_.size());
    for (const auto &entry : items_) {
        rows.push_back(entry.second);
    }
    return rows;
}

std::vector<std::pair<std::string, int>> Registry::lang_pairs() const {
    vector<pair<string, int>> pairs;
    pairs.reserve(langs_.size());
    for (const auto &entry : langs_) {
        pairs.push_back(entry);
    }
    return pairs;
}

int Registry::lang_count(const std::string &lang) const {
    auto found = langs_.find(lang);
    if (found == langs_.end()) {
        return 0;
    }
    return found->second;
}

} // namespace engine
