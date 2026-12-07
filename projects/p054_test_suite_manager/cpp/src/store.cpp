#include "app.hpp"

ll scoreOf(const CaseItem &item) {
    return static_cast<ll>(item.priority) * 20000 + (DURATION_MAX - item.duration);
}

bool hasSuite(const Store &st, const std::string &sid) {
    std::map<std::string, long long>::const_iterator it = st.suites.find(sid);
    return it != st.suites.end();
}

std::string addSuite(Store &st, const std::string &sid, ll budget) {
    if (hasSuite(st, sid)) {
        return "DUP";
    }
    if (st.suites.size() >= static_cast<size_t>(MAX_SUITES)) {
        return "LIMIT";
    }
    st.suites[sid] = budget;
    st.suiteOrder.push_back(sid);
    return "";
}

std::string addCase(Store &st, const CaseItem &item) {
    if (st.cases.find(item.cid) != st.cases.end()) {
        return "DUP";
    }
    if (st.cases.size() >= static_cast<size_t>(MAX_CASES)) {
        return "LIMIT";
    }
    st.cases[item.cid] = item;
    return "";
}

std::vector<CaseItem> casesFor(const Store &st, const std::string &sid) {
    std::vector<CaseItem> picked;
    std::map<std::string, CaseItem>::const_iterator it = st.cases.begin();
    while (it != st.cases.end()) {
        if (it->second.suite == sid) {
            picked.push_back(it->second);
        }
        ++it;
    }
    return picked;
}

ll foldDurations(const Store &st, const std::string &sid) {
    ll total = 0;
    std::map<std::string, CaseItem>::const_iterator it = st.cases.begin();
    for (; it != st.cases.end(); ++it) {
        if (it->second.suite == sid) {
            total += it->second.duration;
        }
    }
    return total;
}

std::vector<std::string> dropSuite(Store &st, const std::string &sid) {
    std::vector<CaseItem> found = casesFor(st, sid);
    std::vector<std::string> victims;
    for (size_t i = 0; i < found.size(); ++i) {
        victims.push_back(found[i].cid);
        st.cases.erase(found[i].cid);
    }
    if (hasSuite(st, sid)) {
        st.suites.erase(sid);
        for (size_t i = 0; i < st.suiteOrder.size(); ++i) {
            if (st.suiteOrder[i] == sid) {
                st.suiteOrder.erase(st.suiteOrder.begin() + static_cast<long>(i));
                break;
            }
        }
    }
    return victims;
}
