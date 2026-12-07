#include "common.hpp"

using namespace std;
namespace engine {

void jrn_record(Journal& journal, const string& datasetId, const string& rowId,
                bool existed, const vector<i64>& oldValues) {
    JournalEntry entry;
    entry.rowId = rowId;
    entry.existed = existed;
    entry.oldValues = oldValues;
    journal.stacks[datasetId].push_back(entry);
    journal.records += 1;
}

size_t jrn_count(const Journal& journal, const string& datasetId) {
    const auto found = journal.stacks.find(datasetId);
    if (found == journal.stacks.end()) {
        return 0;
    }
    return found->second.size();
}

size_t jrn_undo(Journal& journal, Dataset& dataset, size_t steps) {
    auto found = journal.stacks.find(dataset.ident);
    if (found == journal.stacks.end()) {
        return 0;
    }
    auto& stack = found->second;
    size_t applied = 0;
    while (applied < steps && !stack.empty()) {
        const JournalEntry entry = stack.back();
        stack.pop_back();
        journal.records -= 1;
        if (entry.existed) {
            dataset.rows[entry.rowId] = entry.oldValues;
        } else {
            dataset.rows.erase(entry.rowId);
        }
        applied += 1;
    }
    return applied;
}

string jrn_describe(const Journal& journal, const string& datasetId) {
    return "journal=" + datasetId + " entries=" + to_string(jrn_count(journal, datasetId));
}

string jrn_render_entry(const Journal& journal, const string& datasetId, size_t index) {
    const auto found = journal.stacks.find(datasetId);
    if (found == journal.stacks.end() || index >= found->second.size()) {
        return "";
    }
    const JournalEntry& entry = found->second[index];
    return entry.rowId + " existed=" + (entry.existed ? "1" : "0") +
           " old=" + dom_encode_row(entry.oldValues);
}

}
