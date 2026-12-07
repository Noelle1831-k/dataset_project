#include "common.hpp"
using namespace std;

namespace engine {
void Registry::add(const Source& source) {
    if (get(source.id) != nullptr) throw CliError(Status::Duplicate);
    items_.push_back(dom_clone(source));
}

Source* Registry::get(const string& id) {
    for (Source& item : items_) {
        if (item.id == id) return &item;
    }
    return nullptr;
}

bool Registry::remove(const string& id) {
    for (size_t i = 0; i < items_.size(); ++i) {
        if (items_[i].id != id) continue;
        items_.erase(items_.begin() + static_cast<long>(i));
        return true;
    }
    return false;
}

vector<Source> Registry::values() const {
    return items_;
}

size_t Registry::count() const {
    return items_.size();
}

vector<Source> Registry::snapshot() const {
    vector<Source> saved;
    for (const Source& item : items_) saved.push_back(dom_clone(item));
    return saved;
}

void Registry::restore(const vector<Source>& saved) {
    items_.clear();
    for (const Source& item : saved) items_.push_back(dom_clone(item));
}
}
