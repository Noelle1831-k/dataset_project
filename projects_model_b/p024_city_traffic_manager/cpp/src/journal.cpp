#include "common.hpp"

using namespace std;

namespace engine {
namespace jrn {

void Journal::clear() { entries_.clear(); }

void Journal::append(const Entry &entry) {
    entries_.push_back(entry);
    if (static_cast<i64>(entries_.size()) > 256) entries_.pop_front();
}

void Journal::recordAdd(const std::string &ident) {
    Entry entry;
    entry.op = Op::Add;
    entry.ident = ident;
    append(entry);
}

void Journal::recordUpdate(const Asset &asset) {
    Entry entry;
    entry.op = Op::Update;
    entry.ident = asset.ident;
    entry.asset = asset;
    entry.hasAsset = true;
    append(entry);
}

void Journal::recordRemove(const Asset &asset) {
    Entry entry;
    entry.op = Op::Remove;
    entry.ident = asset.ident;
    entry.asset = asset;
    entry.hasAsset = true;
    append(entry);
}

bool Journal::popLast(i64 count, vector<Entry> *taken) {
    i64 length = static_cast<i64>(entries_.size());
    if (count < 1 || count > length) return false;
    taken->clear();
    for (i64 index = length - count; index < length; ++index) {
        taken->push_back(entries_[static_cast<size_t>(index)]);
    }
    entries_.resize(static_cast<size_t>(length - count));
    return true;
}

i64 Journal::size() const { return static_cast<i64>(entries_.size()); }

}  // namespace jrn
}  // namespace engine
