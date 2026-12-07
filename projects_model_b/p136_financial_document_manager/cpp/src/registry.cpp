#include "common.hpp"

namespace engine {
using namespace std;

bool Registry::contains(const string &id) const {
    return docs_.find(id) != docs_.end();
}

const Document *Registry::find(const string &id) const {
    auto it = docs_.find(id);
    return it == docs_.end() ? nullptr : &it->second;
}

bool Registry::insert(const Document &doc) {
    return docs_.emplace(doc.doc_id, doc).second;
}

bool Registry::replace(const Document &doc) {
    auto it = docs_.find(doc.doc_id);
    if (it == docs_.end()) {
        return false;
    }
    it->second = doc;
    return true;
}

bool Registry::erase(const string &id) {
    return docs_.erase(id) > 0;
}

i64 Registry::count() const {
    return static_cast<i64>(docs_.size());
}

vector<Document> Registry::records() const {
    vector<Document> rows;
    rows.reserve(docs_.size());
    for (const auto &entry : docs_) {
        rows.push_back(entry.second);
    }
    return rows;
}

map<string, Document> Registry::snapshot() const {
    return docs_;
}

void Registry::restore(const map<string, Document> &state) {
    docs_.clear();
    for (const auto &entry : state) {
        docs_.emplace(entry.first, dom_clone(entry.second));
    }
}
}
