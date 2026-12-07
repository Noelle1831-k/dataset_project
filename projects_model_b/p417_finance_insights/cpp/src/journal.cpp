#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record_account(const string& id) {
    JournalEntry entry;
    entry.action = "account";
    entry.txn_id = id;
    entries_.push_back(entry);
}

void Journal::record_record(const string& id) {
    JournalEntry entry;
    entry.action = "record";
    entry.txn_id = id;
    entries_.push_back(entry);
}

void Journal::record_update(const string& id, i64 amount, const string& category) {
    JournalEntry entry;
    entry.action = "update";
    entry.txn_id = id;
    entry.old_amount = amount;
    entry.old_category = category;
    entries_.push_back(entry);
}

void Journal::record_remove(const Transaction& txn) {
    JournalEntry entry;
    entry.action = "remove";
    entry.txn = txn;
    entries_.push_back(entry);
}

int Journal::depth() const { return static_cast<int>(entries_.size()); }

int Journal::rollback(Registry& registry, int steps) {
    for (int i = 0; i < steps; ++i) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.action == "account") registry.drop_account(entry.txn_id);
        else if (entry.action == "record") {
            Transaction removed;
            registry.remove_transaction(entry.txn_id, removed);
        } else if (entry.action == "update") {
            registry.revise_transaction(entry.txn_id, entry.old_amount, entry.old_category);
        } else if (entry.action == "remove") {
            registry.add_transaction(entry.txn);
        }
    }
    return static_cast<int>(entries_.size());
}
