#include "app.hpp"

bool matches(const CaseItem &item, const std::string &sid, int minPriority) {
    if (item.suite != sid) {
        return false;
    }
    if (item.priority < minPriority) {
        return false;
    }
    return true;
}

std::vector<CaseItem> scanSuite(const Store &st, const std::string &sid, int minPriority) {
    std::vector<CaseItem> found;
    std::map<std::string, CaseItem>::const_iterator it = st.cases.begin();
    while (it != st.cases.end()) {
        const CaseItem &item = it->second;
        if (!matches(item, sid, minPriority)) {
            ++it;
            continue;
        }
        if (item.duration <= 0) {
            ++it;
            continue;
        }
        found.push_back(item);
        ++it;
    }
    std::sort(found.begin(), found.end(), priorityLess);
    return found;
}

std::vector<std::string> cmdQuery(Store &st, History &hist, const std::vector<std::string> &toks) {
    (void)hist;
    std::vector<std::string> out;
    if (toks.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    const std::string &sid = toks[1];
    if (!validId(sid)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!hasSuite(st, sid)) {
        out.push_back("ERR NO_SUITE");
        return out;
    }
    std::vector<CaseItem> rows = scanSuite(st, sid, 1);
    out.push_back("QUERY " + sid + " " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); ++i) {
        const CaseItem &item = rows[i];
        out.push_back(
            "C " + item.cid + " " + std::to_string(item.priority) + " " +
            std::to_string(item.duration) + " " + std::to_string(scoreOf(item)));
    }
    return out;
}
