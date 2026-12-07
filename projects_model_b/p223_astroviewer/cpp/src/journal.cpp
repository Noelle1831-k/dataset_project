#include "common.hpp"

namespace engine {
namespace jrn {

Journal::Journal(reg::Registry &registry, i64 limit)
    : registry_(registry), limit_(limit) {}

void Journal::push(const Entry &entry) {
    if (static_cast<i64>(entries_.size()) >= limit_) {
        entries_.pop_front();
    }
    entries_.push_back(entry);
}

void Journal::record_insert(const std::string &oid) {
    Entry entry;
    entry.action = 'A';
    entry.oid = oid;
    push(entry);
}

void Journal::record_patch(const Entity &before) {
    Entry entry;
    entry.action = 'M';
    entry.oid = before.oid;
    entry.has_before = true;
    entry.before = before;
    push(entry);
}

void Journal::record_delete(const Entity &before) {
    Entry entry;
    entry.action = 'D';
    entry.oid = before.oid;
    entry.has_before = true;
    entry.before = before;
    push(entry);
}

void Journal::replay(const Entry &entry) {
    if (entry.action == 'A') {
        if (registry_.get(entry.oid) != nullptr) {
            registry_.drop(entry.oid);
        }
    } else if (entry.action == 'M') {
        if (entry.has_before) {
            registry_.replace(entry.before);
        }
    } else if (entry.action == 'D') {
        if (entry.has_before && registry_.get(entry.oid) == nullptr) {
            registry_.insert(entry.before);
        }
    }
}

std::vector<std::string> Journal::rollback(const std::vector<std::string> &tokens) {
    const std::vector<std::string> allowed = {"n"};
    std::map<std::string, std::string> pairs = lex::parse_pairs(tokens, allowed);
    lex::require_keys(pairs, allowed);
    i64 steps = lex::decode_int(pairs.at("n"), 1, ROLLBACK_MAX);
    if (steps > depth()) {
        fail("ROLLBACK");
    }
    for (i64 i = 0; i < steps; ++i) {
        replay(entries_.back());
        entries_.pop_back();
    }
    return {"OK ROLLBACK reverted=" + itos(steps) + " count=" + itos(registry_.size())};
}

}  // namespace jrn
}  // namespace engine
