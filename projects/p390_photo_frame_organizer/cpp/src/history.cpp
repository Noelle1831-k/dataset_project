#include "app.hpp"

int historyRecord(History &history, const string &kind, const string &a, const string &b, long long num) {
    Entry entry;
    history.seq += 1;
    entry.seq = history.seq;
    entry.kind = kind;
    entry.a = a;
    entry.b = b;
    entry.num = num;
    history.entries.push_back(entry);
    if ((int)history.entries.size() > MAX_ENTRIES) {
        vector<Entry> kept;
        for (size_t i = 1; i < history.entries.size(); i += 1) {
            kept.push_back(history.entries[i]);
        }
        history.entries = kept;
    }
    return (int)history.entries.size() - 1;
}

void historyAttachFrame(History &history, int index, const Frame &frame) {
    if (index < 0 || index >= (int)history.entries.size()) {
        return;
    }
    history.entries[index].hasSnap = true;
    history.entries[index].snapFrame = frame;
}

void historyAttachPrev(History &history, int index, bool hasPrev, const string &prev) {
    if (index < 0 || index >= (int)history.entries.size()) {
        return;
    }
    history.entries[index].hasPrev = hasPrev;
    history.entries[index].prevPhoto = prev;
}

bool historyPop(History &history, Entry &out) {
    if (history.entries.empty()) {
        return false;
    }
    out = history.entries.back();
    history.entries.pop_back();
    return true;
}

void historyRender(History &history, int limit, string &head, vector<string> &lines) {
    lines.clear();
    int total = (int)history.entries.size();
    int take = total;
    if (limit < take) {
        take = limit;
    }
    int index = total - 1;
    int count = 0;
    while (index >= 0 && count < take) {
        Entry &entry = history.entries[index];
        string b = entry.b;
        if (entry.kind == "FRAME" || entry.kind == "DELETE" || entry.kind == "CATEGORY") {
            b = "-";
        }
        char seqBuffer[24];
        std::snprintf(seqBuffer, sizeof(seqBuffer), "%d", entry.seq);
        lines.push_back("EV " + string(seqBuffer) + " " + entry.kind + " " + entry.a + " " + b);
        index -= 1;
        count += 1;
    }
    char headBuffer[32];
    std::snprintf(headBuffer, sizeof(headBuffer), "%d", total);
    head = "HISTORY " + string(headBuffer);
}
