#include "common.hpp"

namespace engine {

bool Registry::add(const Document &doc) {
    if (docs_.count(doc.id) != 0) {
        return false;
    }
    docs_.emplace(doc.id, doc);
    return true;
}

Document *Registry::get(const std::string &id) {
    auto item = docs_.find(id);
    return item == docs_.end() ? nullptr : &item->second;
}

const Document *Registry::get(const std::string &id) const {
    auto item = docs_.find(id);
    return item == docs_.end() ? nullptr : &item->second;
}

bool Registry::remove(const std::string &id) {
    return docs_.erase(id) != 0;
}

std::vector<Document> Registry::ordered() const {
    std::vector<Document> result;
    result.reserve(docs_.size());
    for (const auto &item : docs_) {
        result.push_back(item.second);
    }
    std::sort(result.begin(), result.end(), [](const Document &left, const Document &right) {
        return left.id < right.id;
    });
    return result;
}

i64 Registry::size() const {
    return static_cast<i64>(docs_.size());
}

i64 Registry::active_count() const {
    i64 total = 0;
    for (const auto &item : docs_) {
        if (item.second.status == Lifecycle::Active) {
            total += 1;
        }
    }
    return total;
}

i64 Registry::archived_count() const {
    return size() - active_count();
}

}  // namespace engine
