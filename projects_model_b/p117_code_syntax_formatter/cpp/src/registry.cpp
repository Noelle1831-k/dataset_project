#include "common.hpp"

using namespace std;
using namespace engine;

Document Registry::add(Document document) {
    if (documents_.count(document.ident) != 0) throw EngineError("EXISTS");
    documents_[document.ident] = document;
    language_counts_[document.lang] += 1;
    return document;
}

Document Registry::put(Document document) {
    auto previous = documents_.find(document.ident);
    if (previous != documents_.end() && previous->second.lang != document.lang) {
        language_counts_[previous->second.lang] -= 1;
        language_counts_[document.lang] += 1;
    } else if (previous == documents_.end()) {
        language_counts_[document.lang] += 1;
    }
    documents_[document.ident] = document;
    return document;
}

Document& Registry::get(const string& ident) {
    auto found = documents_.find(ident);
    if (found == documents_.end()) throw EngineError("NOT_FOUND");
    return found->second;
}

const Document* Registry::find(const string& ident) const {
    auto found = documents_.find(ident);
    return found == documents_.end() ? nullptr : &found->second;
}

bool Registry::exists(const string& ident) const {
    return documents_.count(ident) != 0;
}

Document Registry::remove(const string& ident) {
    auto found = documents_.find(ident);
    if (found == documents_.end()) throw EngineError("NOT_FOUND");
    Document removed = found->second;
    language_counts_[removed.lang] -= 1;
    documents_.erase(found);
    return removed;
}

vector<Document> Registry::all() const {
    vector<Document> values;
    values.reserve(documents_.size());
    for (const auto& entry : documents_) values.push_back(entry.second);
    return values;
}

int Registry::size() const {
    return static_cast<int>(documents_.size());
}
