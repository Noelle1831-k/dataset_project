#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record_create(const string& name) {
    Entry entry;
    entry.kind = "create";
    entry.name = name;
    entries_.push_back(entry);
}

void JournalLog::record_update(const string& name, const string& old_league) {
    Entry entry;
    entry.kind = "update";
    entry.name = name;
    entry.old_league = old_league;
    entries_.push_back(entry);
}

void JournalLog::record_match(const string& name, i64 goals, i64 assists, i64 shots,
                              i64 possession, const string& result,
                              const string& old_last) {
    Entry entry;
    entry.kind = "match";
    entry.name = name;
    entry.goals = goals;
    entry.assists = assists;
    entry.shots = shots;
    entry.possession = possession;
    entry.result = result;
    entry.old_last = old_last;
    entries_.push_back(entry);
}

size_t JournalLog::size() const {
    return entries_.size();
}

int JournalLog::rollback(Registry& registry, int steps) {
    int undone = 0;
    while (undone < steps && !entries_.empty()) {
        const Entry entry = entries_.back();
        entries_.pop_back();
        Team* team = registry.get(entry.name);
        if (entry.kind == "create") {
            registry.remove(entry.name);
        } else if (entry.kind == "update" && team != nullptr) {
            team->league = entry.old_league;
        } else if (entry.kind == "match" && team != nullptr) {
            undo_match(*team, entry.goals, entry.assists, entry.shots,
                       entry.possession, entry.result, entry.old_last);
        }
        undone += 1;
    }
    return undone;
}
