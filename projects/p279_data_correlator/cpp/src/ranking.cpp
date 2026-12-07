#include "app.hpp"

struct RankRow {
    std::string id;
    int value;
};

static bool stronger(const RankRow &left, const RankRow &right) {
    long long la = left.value < 0 ? -(long long)left.value : left.value;
    long long ra = right.value < 0 ? -(long long)right.value : right.value;
    if (la != ra) {
        return la > ra;
    }
    return left.id < right.id;
}

std::string handleTop(Store &store, const std::vector<std::string> &toks) {
    if (toks.size() != 2) {
        return ERR_SYNTAX;
    }
    int limit = 0;
    if (!parsePositive(toks[1], 1, MAX_DATASETS, limit)) {
        return ERR_ARG;
    }
    std::vector<RankRow> rows;
    std::vector<std::string> ids = store.sortedIds();
    for (size_t i = 0; i < ids.size(); ++i) {
        Dataset *item = store.find(ids[i]);
        if (item == NULL || item->size() < 2) {
            continue;
        }
        int value = 0;
        if (!pearsonBps(*item, value)) {
            continue;
        }
        RankRow row;
        row.id = ids[i];
        row.value = value;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), stronger);
    if (rows.empty()) {
        return "OK c=0 -";
    }
    int picked = (int)rows.size() < limit ? (int)rows.size() : limit;
    std::string body = "OK c=" + std::to_string(picked) + " ";
    for (int i = 0; i < picked; ++i) {
        if (i > 0) {
            body += " ";
        }
        body += rows[i].id + ":" + std::to_string(rows[i].value);
    }
    return body;
}
