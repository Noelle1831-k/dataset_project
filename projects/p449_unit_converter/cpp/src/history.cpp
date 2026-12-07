#include "app.hpp"

using namespace std;

UnitHistory::UnitHistory() {
    this->undone = 0;
}

void UnitHistory::recordDefine(const Unit &rec) {
    UndoEntry entry;
    entry.kind = "define";
    entry.rec = rec;
    this->log.push_back(entry);
}

void UnitHistory::recordRemove(const Unit &rec) {
    UndoEntry entry;
    entry.kind = "remove";
    entry.rec = rec;
    this->log.push_back(entry);
}

void UnitHistory::recordConv(const string &src, const string &dst, long long value,
                             long long out) {
    ConvRecord row;
    row.src = src;
    row.dst = dst;
    row.value = value;
    row.out = out;
    this->convs.push_back(row);
    if ((int)this->convs.size() > CONV_LIMIT) {
        this->convs.erase(this->convs.begin());
    }
}

int UnitHistory::undo(Store &store, int count) {
    int available = (int)this->log.size();
    int take = count > available ? available : count;
    int done = 0;
    while (done < take) {
        UndoEntry entry = this->log.back();
        this->log.pop_back();
        if (entry.kind == "define") {
            store.remove(entry.rec.name, NULL);
        } else {
            store.insert(entry.rec.name, entry.rec.dim, entry.rec.factor,
                         entry.rec.offset, false);
        }
        done += 1;
        this->undone += 1;
    }
    return done;
}

vector<ConvRecord> UnitHistory::recent(int count) {
    int total = (int)this->convs.size();
    int take = count > total ? total : count;
    vector<ConvRecord> out;
    int index = total - 1;
    while (index >= 0 && (int)out.size() < take) {
        out.push_back(this->convs[(size_t)index]);
        index -= 1;
    }
    return out;
}

int UnitHistory::convCount() {
    return (int)this->convs.size();
}
