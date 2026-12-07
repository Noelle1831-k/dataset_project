#include "app.hpp"

static std::vector<std::string> one(const std::string &line) {
    std::vector<std::string> out;
    out.push_back(line);
    return out;
}

void pushRecord(History &hist, const Record &rec) {
    hist.push_back(rec);
    while (hist.size() > static_cast<size_t>(500)) {
        hist.erase(hist.begin());
    }
}

std::vector<std::string> cmdUndo(Store &st, History &hist, const std::vector<std::string> &toks) {
    if (toks.size() != 1) {
        return one("ERR ARG");
    }
    if (hist.empty()) {
        return one("ERR EMPTY");
    }
    Record rec = hist.back();
    hist.pop_back();
    if (rec.op == "SUITE") {
        dropSuite(st, rec.sid);
        return one("OK UNDO SUITE");
    }
    if (rec.op == "CASE") {
        st.cases.erase(rec.item.cid);
        return one("OK UNDO CASE");
    }
    if (rec.op == "UPDATE") {
        st.cases[rec.item.cid] = rec.item;
        return one("OK UNDO UPDATE");
    }
    if (rec.op == "DEL") {
        st.cases[rec.item.cid] = rec.item;
        return one("OK UNDO DEL");
    }
    return one("ERR CMD");
}
