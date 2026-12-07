#include "app.hpp"

void storeInit(Store &st) {
    st.species.clear();
    st.runs.clear();
    st.nextRunId = 1;
}

void storeReset(Store &st) {
    storeInit(st);
}

Species *getSpecies(Store &st, const string &sid) {
    map<string, Species>::iterator it = st.species.find(sid);
    if (it == st.species.end()) {
        return NULL;
    }
    return &(it->second);
}

bool canAddSpecies(Store &st, const string &sid) {
    if (st.species.find(sid) != st.species.end()) {
        return true;
    }
    return (int)st.species.size() < MAX_SPECIES;
}

bool putSpecies(Store &st, const Species &sp) {
    bool existed = st.species.find(sp.sid) != st.species.end();
    st.species[sp.sid] = sp;
    return existed;
}

bool removeSpecies(Store &st, const string &sid) {
    map<string, Species>::iterator it = st.species.find(sid);
    if (it == st.species.end()) {
        return false;
    }
    st.species.erase(it);
    return true;
}

bool addRun(Store &st, const RunRecord &rec) {
    if ((int)st.runs.size() >= MAX_RUNS) {
        return false;
    }
    st.runs.push_back(rec);
    if (rec.runId >= st.nextRunId) {
        st.nextRunId = rec.runId + 1;
    }
    return true;
}

RunRecord *findRun(Store &st, int runId) {
    for (size_t i = 0; i < st.runs.size(); i += 1) {
        if (st.runs[i].runId == runId) {
            return &st.runs[i];
        }
    }
    return NULL;
}

bool popRun(Store &st, RunRecord &out) {
    if (st.runs.size() == 0) {
        return false;
    }
    out = st.runs.back();
    st.runs.pop_back();
    return true;
}
