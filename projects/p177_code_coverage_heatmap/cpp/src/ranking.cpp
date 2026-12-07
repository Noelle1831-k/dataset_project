#include "app.hpp"

#include <algorithm>

struct RankRow {
    long long bp;
    std::string id;
    std::string module;
};

static bool rowLess(const RankRow &left, const RankRow &right) {
    if (left.bp != right.bp) {
        return left.bp < right.bp;
    }
    return left.id < right.id;
}

std::vector<std::string> handleRank(Store &storePtr, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!expectArgs(args, 1, 2)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    long long limit = parsePositive(args[0]);
    if (limit < 0) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::string module;
    if (!parseModule(args, 1, module)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::vector<std::string> ids = moduleIds(storePtr, module);
    std::vector<RankRow> rows;
    for (size_t i = 0; i < ids.size(); ++i) {
        Record *rec = storePtr.find(ids[i]);
        if (rec == NULL) {
            continue;
        }
        RankRow row;
        row.bp = recordBp(*rec);
        row.id = rec->fileId;
        row.module = rec->module;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), rowLess);
    std::vector<std::string> selected;
    size_t index = 0;
    while (index < rows.size() && (long long)index < limit) {
        std::string line = std::to_string(index + 1) + " " + rows[index].id;
        line += " " + rows[index].module + " " + std::to_string(rows[index].bp);
        selected.push_back(line);
        index += 1;
    }
    lines.push_back("RANK " + std::to_string(selected.size()));
    for (size_t i = 0; i < selected.size(); ++i) {
        lines.push_back(selected[i]);
    }
    return lines;
}
