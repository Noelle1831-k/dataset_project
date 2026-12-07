#include "app.hpp"

static bool lessById(const RunRecord &a, const RunRecord &b) {
    return a.runId < b.runId;
}

vector<RunRecord> selectAll(Store &st) {
    vector<RunRecord> rows = st.runs;
    sort(rows.begin(), rows.end(), lessById);
    return rows;
}

vector<RunRecord> selectByVerdict(Store &st, const string &verdict) {
    vector<RunRecord> out;
    for (size_t i = 0; i < st.runs.size(); i += 1) {
        if (st.runs[i].verdict == verdict) {
            out.push_back(st.runs[i]);
        }
    }
    sort(out.begin(), out.end(), lessById);
    return out;
}

bool filterQuery(Store &st, bool hasFilter, const string &raw, vector<RunRecord> &rows, string &err) {
    if (!hasFilter) {
        rows = selectAll(st);
        return true;
    }
    string canonical;
    if (!parseVerdict(raw, canonical)) {
        err = "BADARG";
        return false;
    }
    rows = selectByVerdict(st, canonical);
    return true;
}

vector<RunRecord> scanRange(Store &st, int lowId, int highId) {
    vector<RunRecord> rows;
    for (size_t i = 0; i < st.runs.size(); i += 1) {
        if (st.runs[i].runId < lowId) {
            continue;
        }
        if (st.runs[i].runId > highId) {
            continue;
        }
        rows.push_back(st.runs[i]);
    }
    sort(rows.begin(), rows.end(), lessById);
    return rows;
}

void countByVerdict(Store &st, int &exergic, int &endergic, int &neutral) {
    exergic = 0;
    endergic = 0;
    neutral = 0;
    for (size_t i = 0; i < st.runs.size(); i += 1) {
        const string &v = st.runs[i].verdict;
        if (v == "EXERGIC") {
            exergic += 1;
        } else if (v == "ENDERGIC") {
            endergic += 1;
        } else {
            neutral += 1;
        }
    }
}
