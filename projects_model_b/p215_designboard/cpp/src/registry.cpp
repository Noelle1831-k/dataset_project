#include "common.hpp"

namespace engine {

Element* Registry::find(const string& eid) {
    const unordered_map<string, std::size_t>::iterator found = index_.find(eid);
    if (found == index_.end()) {
        return nullptr;
    }
    return &items_[found->second];
}

void Registry::add(const Element& element) {
    if (index_.find(element.eid) != index_.end()) {
        throw Failure("DUP_ID");
    }
    index_[element.eid] = items_.size();
    items_.push_back(element);
}

bool Registry::has(const string& eid) const {
    return index_.find(eid) != index_.end();
}

const Element& Registry::get(const string& eid) const {
    const unordered_map<string, std::size_t>::const_iterator found = index_.find(eid);
    if (found == index_.end()) {
        throw Failure("NOT_FOUND");
    }
    return items_[found->second];
}

Element& Registry::get_mut(const string& eid) {
    Element* element = find(eid);
    if (element == nullptr) {
        throw Failure("NOT_FOUND");
    }
    return *element;
}

vector<string> Registry::ids() const {
    vector<string> rows;
    rows.reserve(items_.size());
    for (const Element& element : items_) {
        rows.push_back(element.eid);
    }
    return rows;
}

vector<Element> Registry::elements() const {
    return items_;
}

int Registry::count() const {
    return static_cast<int>(items_.size());
}

int Registry::edge_count() const {
    return static_cast<int>(edges_.size());
}

void Registry::link(const string& source, const string& target, const string& label) {
    get(source);
    get(target);
    if (source == target) {
        throw Failure("BAD_ARG");
    }
    for (const Edge& edge : edges_) {
        if (edge.from == source && edge.to == target && edge.label == label) {
            throw Failure("DUP_EDGE");
        }
    }
    Edge edge;
    edge.from = source;
    edge.to = target;
    edge.label = label;
    edges_.push_back(edge);
}

vector<pair<string, string>> Registry::outgoing(const string& eid) const {
    vector<pair<string, string>> rows;
    for (const Edge& edge : edges_) {
        if (edge.from == eid) {
            rows.push_back(std::make_pair(edge.to, edge.label));
        }
    }
    return rows;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.rev = rev;
    snap.items = items_;
    snap.edges = edges_;
    for (const Element& element : items_) {
        snap.order.push_back(element.eid);
    }
    return snap;
}

void Registry::restore(const Snapshot& snap) {
    items_ = snap.items;
    edges_ = snap.edges;
    rev = snap.rev;
    index_.clear();
    for (std::size_t index = 0; index < items_.size(); ++index) {
        index_[items_[index].eid] = index;
    }
}

void Registry::totals(int& element_count, int& edge_count_out, i64& area) const {
    area = 0;
    for (const Element& element : items_) {
        area += static_cast<i64>(box_area(element));
    }
    element_count = count();
    edge_count_out = edge_count();
}

}  // namespace engine
