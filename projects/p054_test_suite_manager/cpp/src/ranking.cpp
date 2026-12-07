#include "app.hpp"

bool priorityLess(const CaseItem &left, const CaseItem &right) {
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    if (left.duration != right.duration) {
        return left.duration < right.duration;
    }
    return left.cid < right.cid;
}

bool scoreLess(const CaseItem &left, const CaseItem &right) {
    ll leftScore = scoreOf(left);
    ll rightScore = scoreOf(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left.duration != right.duration) {
        return left.duration < right.duration;
    }
    return left.cid < right.cid;
}

std::vector<std::string> cmdRank(Store &st, History &hist, const std::vector<std::string> &toks) {
    (void)hist;
    std::vector<std::string> out;
    if (toks.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    ll k = 0;
    if (!parseUint(toks[1], k)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (k < 1 || k > 50) {
        out.push_back("ERR RANGE");
        return out;
    }
    std::vector<CaseItem> rows;
    std::map<std::string, CaseItem>::const_iterator it = st.cases.begin();
    for (; it != st.cases.end(); ++it) {
        rows.push_back(it->second);
    }
    std::sort(rows.begin(), rows.end(), scoreLess);
    size_t limit = static_cast<size_t>(k);
    if (rows.size() < limit) {
        limit = rows.size();
    }
    out.push_back("RANK " + std::to_string(limit));
    int position = 1;
    for (size_t i = 0; i < limit; ++i) {
        const CaseItem &item = rows[i];
        out.push_back(
            "R " + std::to_string(position) + " " + item.cid + " " +
            std::to_string(scoreOf(item)) + " " + item.suite);
        position += 1;
    }
    return out;
}

std::vector<std::string> cmdSchedule(Store &st, History &hist, const std::vector<std::string> &toks) {
    (void)hist;
    std::vector<std::string> out;
    if (toks.size() != 3) {
        out.push_back("ERR ARG");
        return out;
    }
    const std::string &sid = toks[1];
    if (!validId(sid)) {
        out.push_back("ERR ARG");
        return out;
    }
    ll capacity = 0;
    if (!parseUint(toks[2], capacity)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (capacity > 1000000) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (!hasSuite(st, sid)) {
        out.push_back("ERR NO_SUITE");
        return out;
    }
    std::vector<CaseItem> candidates = casesFor(st, sid);
    std::sort(candidates.begin(), candidates.end(), priorityLess);
    ll used = 0;
    int skipped = 0;
    std::vector<CaseItem> picked;
    for (size_t i = 0; i < candidates.size(); ++i) {
        const CaseItem &item = candidates[i];
        if (used + item.duration <= capacity) {
            used += item.duration;
            picked.push_back(item);
        } else {
            skipped += 1;
        }
    }
    out.push_back(
        "SCHED " + sid + " " + std::to_string(picked.size()) + " " + std::to_string(used) + " " +
        std::to_string(skipped));
    for (size_t i = 0; i < picked.size(); ++i) {
        const CaseItem &item = picked[i];
        out.push_back(
            "PICK " + item.cid + " " + std::to_string(item.priority) + " " +
            std::to_string(item.duration));
    }
    return out;
}
