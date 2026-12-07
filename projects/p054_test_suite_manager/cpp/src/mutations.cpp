#include "app.hpp"

static std::vector<std::string> one(const std::string &line) {
    std::vector<std::string> out;
    out.push_back(line);
    return out;
}

std::vector<std::string> cmdSuite(Store &st, History &hist, const std::vector<std::string> &toks) {
    if (toks.size() != 3) {
        return one("ERR ARG");
    }
    const std::string &sid = toks[1];
    if (!validId(sid)) {
        return one("ERR ARG");
    }
    ll budget = 0;
    if (!parseUint(toks[2], budget)) {
        return one("ERR ARG");
    }
    if (budget > 1000000) {
        return one("ERR RANGE");
    }
    std::string failure = addSuite(st, sid, budget);
    if (!failure.empty()) {
        return one("ERR " + failure);
    }
    Record rec;
    rec.op = "SUITE";
    rec.sid = sid;
    rec.hasItem = false;
    pushRecord(hist, rec);
    return one("OK SUITE " + sid);
}

std::vector<std::string> cmdCase(Store &st, History &hist, const std::vector<std::string> &toks) {
    if (toks.size() != 5) {
        return one("ERR ARG");
    }
    const std::string &cid = toks[1];
    const std::string &sid = toks[2];
    if (!validId(cid) || !validId(sid)) {
        return one("ERR ARG");
    }
    ll priority = 0;
    ll duration = 0;
    if (!parseUint(toks[3], priority) || !parseUint(toks[4], duration)) {
        return one("ERR ARG");
    }
    if (priority < 1 || priority > 5) {
        return one("ERR RANGE");
    }
    if (duration < 1 || duration > DURATION_MAX) {
        return one("ERR RANGE");
    }
    if (!hasSuite(st, sid)) {
        return one("ERR NO_SUITE");
    }
    CaseItem item;
    item.cid = cid;
    item.suite = sid;
    item.priority = static_cast<int>(priority);
    item.duration = static_cast<int>(duration);
    std::string failure = addCase(st, item);
    if (!failure.empty()) {
        return one("ERR " + failure);
    }
    Record rec;
    rec.op = "CASE";
    rec.sid = sid;
    rec.item = item;
    rec.hasItem = true;
    pushRecord(hist, rec);
    return one("OK CASE " + cid);
}

std::vector<std::string> cmdUpdate(Store &st, History &hist, const std::vector<std::string> &toks) {
    if (toks.size() != 4) {
        return one("ERR ARG");
    }
    const std::string &cid = toks[1];
    if (!validId(cid)) {
        return one("ERR ARG");
    }
    ll priority = 0;
    ll duration = 0;
    if (!parseUint(toks[2], priority) || !parseUint(toks[3], duration)) {
        return one("ERR ARG");
    }
    if (priority < 1 || priority > 5) {
        return one("ERR RANGE");
    }
    if (duration < 1 || duration > DURATION_MAX) {
        return one("ERR RANGE");
    }
    std::map<std::string, CaseItem>::iterator it = st.cases.find(cid);
    if (it == st.cases.end()) {
        return one("ERR NO_CASE");
    }
    Record rec;
    rec.op = "UPDATE";
    rec.item = it->second;
    rec.hasItem = true;
    pushRecord(hist, rec);
    it->second.priority = static_cast<int>(priority);
    it->second.duration = static_cast<int>(duration);
    return one("OK UPDATE " + cid);
}

std::vector<std::string> cmdDel(Store &st, History &hist, const std::vector<std::string> &toks) {
    if (toks.size() != 2) {
        return one("ERR ARG");
    }
    const std::string &cid = toks[1];
    if (!validId(cid)) {
        return one("ERR ARG");
    }
    std::map<std::string, CaseItem>::iterator it = st.cases.find(cid);
    if (it == st.cases.end()) {
        return one("ERR NO_CASE");
    }
    Record rec;
    rec.op = "DEL";
    rec.item = it->second;
    rec.hasItem = true;
    pushRecord(hist, rec);
    st.cases.erase(it);
    return one("OK DEL " + cid);
}
