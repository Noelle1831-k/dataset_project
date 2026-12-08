#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const FileRecord &record) {
    items_[record.file_id] = record;
    order_.push_back(record.file_id);
}

FileRecord *Registry::get(const string &fileId) {
    auto found = items_.find(fileId);
    return found == items_.end() ? nullptr : &found->second;
}

const FileRecord *Registry::get(const string &fileId) const {
    auto found = items_.find(fileId);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &fileId) {
    if (items_.find(fileId) == items_.end()) {
        return false;
    }
    items_.erase(fileId);
    auto position = find(order_.begin(), order_.end(), fileId);
    if (position != order_.end()) {
        order_.erase(position);
    }
    return true;
}

vector<FileRecord> Registry::records() const {
    vector<FileRecord> output;
    for (const string &fileId : order_) {
        output.push_back(items_.at(fileId));
    }
    return output;
}

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

vector<FileRecord> Registry::audited() const {
    vector<FileRecord> output;
    for (const FileRecord &record : records()) {
        if (record.audits > 0) {
            output.push_back(record);
        }
    }
    return output;
}

RegistryState Registry::capture() const {
    RegistryState state;
    state.order = order_;
    state.items = records();
    return state;
}

void Registry::restore(const RegistryState &state) {
    items_.clear();
    order_.clear();
    for (const FileRecord &source : state.items) {
        FileRecord copy = dom_clone(source);
        items_[copy.file_id] = copy;
        order_.push_back(copy.file_id);
    }
}
