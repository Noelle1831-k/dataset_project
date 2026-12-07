#include "app.hpp"

struct ScanResult {
    int count;
    long long total;
    std::vector<int> hits;
};

ScanResult windowScan(const Dataset &item, int lo, int hi) {
    ScanResult scan;
    scan.count = 0;
    scan.total = 0;
    for (int i = 0; i < item.size(); ++i) {
        int x = item.xs[i];
        if (x < lo || x > hi) {
            continue;
        }
        scan.count += 1;
        scan.total += item.ys[i];
        scan.hits.push_back(i + 1);
    }
    return scan;
}

std::string handleRange(Store &store, const std::vector<std::string> &toks) {
    if (toks.size() != 4) {
        return ERR_SYNTAX;
    }
    Dataset *item = store.find(toks[1]);
    if (item == NULL) {
        return ERR_NO_DS;
    }
    int lo = 0;
    int hi = 0;
    if (!parseCoord(toks[2], lo) || !parseCoord(toks[3], hi)) {
        return ERR_ARG;
    }
    ScanResult scan = windowScan(*item, lo, hi);
    std::string tag = "-";
    if (!scan.hits.empty()) {
        tag.clear();
        for (size_t i = 0; i < scan.hits.size(); ++i) {
            if (i > 0) {
                tag += ",";
            }
            tag += std::to_string(scan.hits[i]);
        }
    }
    return "OK count=" + std::to_string(scan.count) + " sy=" +
           std::to_string(scan.total) + " idx=" + tag;
}

std::string handleList(Store &store, const std::vector<std::string> &toks) {
    if (toks.size() != 1) {
        return ERR_SYNTAX;
    }
    std::vector<std::string> ids = store.sortedIds();
    if (ids.empty()) {
        return "OK c=0 -";
    }
    std::string body = "OK c=" + std::to_string((int)ids.size()) + " ";
    for (size_t i = 0; i < ids.size(); ++i) {
        Dataset *item = store.find(ids[i]);
        if (i > 0) {
            body += " ";
        }
        body += ids[i] + ":" + item->name + ":" +
                std::to_string(item->size());
    }
    return body;
}
