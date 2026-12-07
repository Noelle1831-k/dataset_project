#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::rebuild_index() {
    index_.clear();
    for (size_t index = 0; index < items_.size(); ++index) {
        index_[items_[index].concept_id] = index;
    }
}

i64 Registry::allocate_seq() {
    next_seq_ += 1;
    return next_seq_;
}

size_t Registry::count() const {
    return items_.size();
}

bool Registry::contains(const string &concept_id) const {
    return index_.find(concept_id) != index_.end();
}

void Registry::add(const Concept &concept) {
    if (contains(concept.concept_id)) throw ProtocolError("EXISTS");
    items_.push_back(concept);
    index_[concept.concept_id] = items_.size() - 1;
}

void Registry::put(const Concept &concept) {
    auto position = index_.find(concept.concept_id);
    if (position == index_.end()) {
        index_[concept.concept_id] = items_.size();
        items_.push_back(concept);
    } else {
        items_[position->second] = concept;
    }
}

const Concept *Registry::find(const string &concept_id) const {
    auto position = index_.find(concept_id);
    if (position == index_.end()) return nullptr;
    return &items_[position->second];
}

bool Registry::get(const string &concept_id, Concept &out) const {
    const Concept *item = find(concept_id);
    if (item == nullptr) return false;
    out = *item;
    return true;
}

bool Registry::remove(const string &concept_id, Concept &removed) {
    auto position = index_.find(concept_id);
    if (position == index_.end()) return false;
    removed = items_[position->second];
    items_.erase(items_.begin() + static_cast<i64>(position->second));
    rebuild_index();
    return true;
}

vector<Concept> Registry::all_items() const {
    vector<Concept> result = items_;
    sort(result.begin(), result.end(),
         [](const Concept &left, const Concept &right) { return left.seq < right.seq; });
    return result;
}

size_t Registry::field_count() const {
    set<string> fields;
    for (const Concept &item : items_) fields.insert(item.field_name);
    return fields.size();
}

vector<Concept> Registry::snapshot() const {
    return items_;
}
