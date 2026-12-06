#include "app.hpp"

std::vector<Record> selectRecords(const Store &store, int cat, int lo, int hi) {
    std::vector<Record> chosen;
    std::vector<std::string> ids = sortedIds(store);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        const Record *rec = findRecord(store, ids[i]);
        if (rec == NULL) {
            continue;
        }
        if (cat >= 0 && categoryIndex(rec->cat) != cat) {
            continue;
        }
        if (rec->level < lo) {
            continue;
        }
        if (rec->level > hi) {
            continue;
        }
        chosen.push_back(*rec);
    }
    return chosen;
}

Lines doList(Store &store, const Lines &args) {
    Lines out;
    if (args.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int cat = -1;
    if (args[0] != "*") {
        cat = categoryIndex(args[0]);
        if (cat < 0) {
            out.push_back("ERR CAT");
            return out;
        }
    }
    int lo = 0;
    if (!parseIntToken(args[1], lo)) {
        out.push_back("ERR ARG");
        return out;
    }
    int hi = 0;
    if (!parseIntToken(args[2], hi)) {
        out.push_back("ERR ARG");
        return out;
    }
    std::vector<Record> chosen = selectRecords(store, cat, lo, hi);
    out.push_back("CNT " + std::to_string(chosen.size()));
    std::size_t index = 0;
    while (index < chosen.size()) {
        out.push_back(recordLine(chosen[index]));
        index += 1;
    }
    return out;
}

int countInRange(const Store &store, int lo, int hi) {
    int total = 0;
    std::vector<std::string> ids = sortedIds(store);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        const Record *rec = findRecord(store, ids[i]);
        if (rec != NULL && rec->level >= lo && rec->level <= hi) {
            total += 1;
        }
    }
    return total;
}
