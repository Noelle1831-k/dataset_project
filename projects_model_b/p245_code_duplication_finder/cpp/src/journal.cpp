#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const string &kind, const string &name,
                        const vector<int> &previous_ids) {
    Entry entry;
    entry.kind = kind;
    entry.name = name;
    entry.previous = previous_ids;
    entries_.push_back(entry);
    if (static_cast<int>(entries_.size()) > MAX_HISTORY) entries_.pop_front();
}

int JournalLog::depth() const {
    return static_cast<int>(entries_.size());
}

int JournalLog::rollback(int count, Repository &repo) {
    for (int step = 0; step < count; ++step) {
        const Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "REGISTER") {
            repo.drop(entry.name);
        } else if (entry.kind == "UPDATE") {
            repo.set_tokens(entry.name, entry.previous);
        } else {
            SourceFile file;
            file.name = entry.name;
            file.token_ids = entry.previous;
            repo.restore(file);
        }
    }
    return static_cast<int>(entries_.size());
}

vector<string> JournalLog::kinds() const {
    vector<string> labels;
    for (const Entry &entry : entries_) labels.push_back(entry.kind);
    return labels;
}

}  // namespace engine
