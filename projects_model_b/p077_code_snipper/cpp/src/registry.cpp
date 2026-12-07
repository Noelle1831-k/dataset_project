#include "common.hpp"

using namespace std;
using namespace engine;

bool Repository::contains(i64 ident) const {
    return items_.find(ident) != items_.end();
}

const Snippet *Repository::get(i64 ident) const {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

void Repository::offer(const Snippet &snippet) {
    langs_[snippet.lang] += 1;
    for (const string &tag : tag_list(snippet)) tags_[tag] += 1;
}

void Repository::retract(const Snippet &snippet) {
    auto lang = langs_.find(snippet.lang);
    if (lang != langs_.end()) {
        lang->second -= 1;
        if (lang->second <= 0) langs_.erase(lang);
    }
    for (const string &tag : tag_list(snippet)) {
        auto found = tags_.find(tag);
        if (found != tags_.end()) {
            found->second -= 1;
            if (found->second <= 0) tags_.erase(found);
        }
    }
}

void Repository::put(const Snippet &snippet) {
    auto found = items_.find(snippet.ident);
    if (found != items_.end()) retract(found->second);
    items_[snippet.ident] = snippet;
    offer(snippet);
}

void Repository::replace(const Snippet &old, const Snippet &fresh) {
    if (old.ident != fresh.ident) fail(Status::BadArg);
    retract(old);
    items_[fresh.ident] = fresh;
    offer(fresh);
}

bool Repository::remove(i64 ident) {
    auto found = items_.find(ident);
    if (found == items_.end()) return false;
    retract(found->second);
    items_.erase(found);
    return true;
}

void Repository::restore(i64 ident, bool existed, const Snippet &snippet) {
    if (!existed) {
        remove(ident);
    } else if (contains(ident)) {
        replace(items_.at(ident), snippet);
    } else {
        put(snippet);
    }
}

vector<Snippet> Repository::list() const {
    vector<Snippet> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) result.push_back(entry.second);
    sort(result.begin(), result.end(), [](const Snippet &left, const Snippet &right) {
        return left.ident < right.ident;
    });
    return result;
}

size_t Repository::count() const { return items_.size(); }
size_t Repository::lang_count() const { return langs_.size(); }
size_t Repository::tag_count() const { return tags_.size(); }
