#include "app.hpp"

std::vector<std::string> handleList(Store &storePtr, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!expectArgs(args, 3, 3)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string module;
    if (!parseModule(args, 0, module)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    long long minBp = parseBounded(args[1], 0, 10000);
    long long maxBp = parseBounded(args[2], 0, 10000);
    if (minBp < 0 || maxBp < 0) {
        lines.push_back("ERR ARG");
        return lines;
    }
    if (minBp > maxBp) {
        lines.push_back("ERR DOMAIN");
        return lines;
    }
    std::vector<std::string> ids = moduleIds(storePtr, module);
    std::vector<std::string> rows;
    for (size_t i = 0; i < ids.size(); ++i) {
        Record *rec = storePtr.find(ids[i]);
        if (rec == NULL) {
            continue;
        }
        long long bp = recordBp(*rec);
        if (bp < minBp || bp > maxBp) {
            continue;
        }
        std::string row = rec->fileId + " " + rec->module + " ";
        row += std::to_string(rec->total) + " " + std::to_string(rec->covered);
        row += " " + std::to_string(bp);
        rows.push_back(row);
    }
    lines.push_back("LIST " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); ++i) {
        lines.push_back(rows[i]);
    }
    return lines;
}
