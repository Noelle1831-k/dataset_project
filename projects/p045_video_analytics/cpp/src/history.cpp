#include "app.hpp"

void record_mutation(Store &st, const std::string &kind, const std::string &vid, bool existed, const Video *snapshot) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.vid = vid;
    entry.existed = existed;
    entry.has_snapshot = (existed && snapshot != nullptr);
    if (entry.has_snapshot) {
        entry.snapshot = clone_video(*snapshot);
    }
    st.history.push_back(entry);
}

long long history_size(const Store &st) {
    return static_cast<long long>(st.history.size());
}

std::string peek_action(const Store &st) {
    if (st.history.empty()) {
        return "";
    }
    return st.history[st.history.size() - 1].kind;
}

long long apply_undo(Store &st, long long n) {
    long long applied = 0;
    while (applied < n) {
        if (st.history.empty()) {
            break;
        }
        HistoryEntry entry = st.history[st.history.size() - 1];
        st.history.pop_back();
        if (entry.existed && entry.has_snapshot) {
            store_insert(st, entry.snapshot);
        } else {
            store_remove(st, entry.vid);
        }
        applied += 1;
    }
    return applied;
}

long long count_actions(const Store &st, const std::string &kind) {
    long long total = 0;
    for (size_t i = 0; i < st.history.size(); ++i) {
        if (st.history[i].kind == kind) {
            total += 1;
        }
    }
    return total;
}
