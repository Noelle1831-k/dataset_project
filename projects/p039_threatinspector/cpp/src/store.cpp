#include "app.hpp"

Rec make_record(const std::string &fid, const std::string &name, int score,
                int size, const std::string &cls, int flags) {
    Rec rec;
    rec.fid = fid;
    rec.name = name;
    rec.cls = cls;
    rec.score = score;
    rec.size = size;
    rec.flags = flags;
    rec.quarantined = false;
    return rec;
}

bool has_record(const Store &st, const std::string &fid) {
    return st.items.find(fid) != st.items.end();
}

Rec *find_record(Store &st, const std::string &fid) {
    std::map<std::string, Rec>::iterator it = st.items.find(fid);
    if (it == st.items.end()) {
        return NULL;
    }
    return &it->second;
}

void insert_record(Store &st, const Rec &rec) {
    st.items[rec.fid] = rec;
}

bool erase_record(Store &st, const std::string &fid) {
    std::map<std::string, Rec>::iterator it = st.items.find(fid);
    if (it == st.items.end()) {
        return false;
    }
    st.items.erase(it);
    return true;
}

int record_count(const Store &st) {
    return static_cast<int>(st.items.size());
}

bool at_capacity(const Store &st) {
    return record_count(st) >= STORE_CAPACITY;
}

std::vector<Rec> all_records(const Store &st) {
    std::vector<Rec> rows;
    std::map<std::string, Rec>::const_iterator it = st.items.begin();
    while (it != st.items.end()) {
        rows.push_back(it->second);
        it++;
    }
    return rows;
}

std::vector<std::string> sorted_ids(const Store &st) {
    std::vector<std::string> ids;
    std::map<std::string, Rec>::const_iterator it = st.items.begin();
    while (it != st.items.end()) {
        ids.push_back(it->first);
        it++;
    }
    return ids;
}

std::vector<int> all_scores(const Store &st) {
    std::vector<int> scores;
    for (const Rec &rec : all_records(st)) {
        scores.push_back(rec.score);
    }
    return scores;
}
