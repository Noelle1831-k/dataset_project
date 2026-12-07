#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record_register(const string &ident) {
    entries_.emplace_back("REGISTER", ident);
}

void JournalLog::record_update(const Expense &previous) {
    JournalEntry entry("UPDATE", previous.ident);
    entry.had_prev = true;
    entry.category = previous.category;
    entry.amount = previous.amount;
    entries_.push_back(entry);
}

void JournalLog::record_remove(const Expense &previous) {
    JournalEntry entry("REMOVE", previous.ident);
    entry.had_prev = true;
    entry.category = previous.category;
    entry.amount = previous.amount;
    entries_.push_back(entry);
}

void JournalLog::record_budget(const string &category, i64 old_limit) {
    JournalEntry entry("BUDGET", category);
    entry.had_prev = old_limit >= 0;
    entry.limit = old_limit >= 0 ? old_limit : 0;
    entries_.push_back(entry);
}

int JournalLog::rewind(Repository &repository, int steps) {
    int actual = min(steps, static_cast<int>(entries_.size()));
    int remaining = actual;
    while (remaining > 0) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "REGISTER") {
            repository.delete_expense(entry.key);
        } else if (entry.kind == "UPDATE" || entry.kind == "REMOVE") {
            repository.replace_expense(
                build_expense(entry.key, entry.category, entry.amount));
        } else if (entry.kind == "BUDGET") {
            if (entry.had_prev) {
                repository.set_budget(entry.key, entry.limit);
            } else {
                repository.clear_budget(entry.key);
            }
        }
        --remaining;
    }
    return actual;
}

int JournalLog::depth() const {
    return static_cast<int>(entries_.size());
}
