#include "common.hpp"

using namespace std;

namespace engine {

bool Repository::intern(const string &word, int &ident) {
    const auto found = pool_.find(word);
    if (found != pool_.end()) {
        ident = found->second;
        return true;
    }
    if (static_cast<int>(words_.size()) >= MAX_TOKEN_POOL) {
        ident = -1;
        return false;
    }
    ident = static_cast<int>(words_.size());
    pool_[word] = ident;
    words_.push_back(word);
    return true;
}

string Repository::word(int ident) const {
    if (ident < 0 || ident >= static_cast<int>(words_.size())) return "?";
    return words_[static_cast<size_t>(ident)];
}

int Repository::size() const {
    return static_cast<int>(files_.size());
}

bool Repository::has(const string &name) const {
    return files_.find(name) != files_.end();
}

const SourceFile *Repository::get(const string &name) const {
    const auto found = files_.find(name);
    if (found == files_.end()) return nullptr;
    return &found->second;
}

vector<string> Repository::names() const {
    vector<string> ordered;
    for (const auto &pair : files_) ordered.push_back(pair.first);
    sort(ordered.begin(), ordered.end());
    return ordered;
}

vector<SourceFile> Repository::files_in_order() const {
    vector<SourceFile> ordered;
    for (const string &name : names()) ordered.push_back(files_.at(name));
    return ordered;
}

bool Repository::add(const SourceFile &entry) {
    if (static_cast<int>(files_.size()) >= MAX_FILES || has(entry.name)) {
        return false;
    }
    files_[entry.name] = entry;
    return true;
}

bool Repository::drop(const string &name) {
    return files_.erase(name) > 0;
}

bool Repository::set_tokens(const string &name, const vector<int> &token_ids) {
    const auto found = files_.find(name);
    if (found == files_.end()) return false;
    found->second.token_ids = token_ids;
    return true;
}

void Repository::restore(const SourceFile &entry) {
    files_[entry.name] = entry;
}

i64 Repository::total_tokens() const {
    i64 total = 0;
    for (const auto &pair : files_) total += static_cast<i64>(pair.second.token_ids.size());
    return total;
}

}  // namespace engine
