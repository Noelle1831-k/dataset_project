#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record_register(const string &dataset_id) {
    JournalEntry entry;
    entry.kind = "register";
    entry.dataset_id = dataset_id;
    entries_.push_back(entry);
    recorded_total_ += 1;
}

void JournalLog::record_append(const string &dataset_id, const string &key) {
    JournalEntry entry;
    entry.kind = "append";
    entry.dataset_id = dataset_id;
    entry.key = key;
    entries_.push_back(entry);
    recorded_total_ += 1;
}

void JournalLog::record_update(const string &dataset_id, const string &key,
                               i64 old_value, const string &old_tag) {
    JournalEntry entry;
    entry.kind = "update";
    entry.dataset_id = dataset_id;
    entry.key = key;
    entry.old_value = old_value;
    entry.old_tag = old_tag;
    entries_.push_back(entry);
    recorded_total_ += 1;
}

void JournalLog::record_remove(const string &dataset_id, const string &key,
                               i64 value, const string &tag) {
    JournalEntry entry;
    entry.kind = "remove";
    entry.dataset_id = dataset_id;
    entry.key = key;
    entry.value = value;
    entry.tag = tag;
    entries_.push_back(entry);
    recorded_total_ += 1;
}

size_t JournalLog::size() const {
    return entries_.size();
}

JournalEntry JournalLog::pop_last() {
    JournalEntry entry = entries_.back();
    entries_.pop_back();
    return entry;
}

bool JournalLog::apply_undo(const JournalEntry &entry, Repository &repo) {
    if (entry.kind == "register") {
        if (!repo.remove(entry.dataset_id)) {
            return false;
        }
        replayed_total_ += 1;
        return true;
    }
    Dataset *dataset = repo.get(entry.dataset_id);
    if (dataset == nullptr) {
        return false;
    }
    if (entry.kind == "append") {
        Observation removed;
        dataset->discard(entry.key, removed);
        replayed_total_ += 1;
        return true;
    }
    if (entry.kind == "update") {
        Observation *observation = dataset->get(entry.key);
        if (observation == nullptr) {
            return false;
        }
        observation->value = entry.old_value;
        observation->tag = entry.old_tag;
        replayed_total_ += 1;
        return true;
    }
    if (entry.kind == "remove") {
        if (!dataset->put(build_observation(entry.key, entry.value, entry.tag))) {
            return false;
        }
        replayed_total_ += 1;
        return true;
    }
    return false;
}
