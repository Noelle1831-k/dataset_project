#include "app.hpp"

std::vector<std::string> handleAdd(Store &storePtr, Journal &journal, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!expectArgs(args, 4, 4)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    const std::string &fileId = args[0];
    const std::string &module = args[1];
    if (!validName(fileId) || !validName(module)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    long long total = parsePositive(args[2]);
    if (total < 0) {
        lines.push_back("ERR ARG");
        return lines;
    }
    long long covered = parseBounded(args[3], 0, total);
    if (covered < 0) {
        lines.push_back("ERR ARG");
        return lines;
    }
    if (storePtr.find(fileId) != NULL) {
        lines.push_back("ERR DOMAIN");
        return lines;
    }
    Record rec;
    rec.fileId = fileId;
    rec.module = module;
    rec.total = total;
    rec.covered = covered;
    storePtr.insert(rec);
    pushEntry(journal, "ADD", fileId, NULL);
    long long bp = coverageBp(total, covered);
    lines.push_back("OK ADD " + fileId + " " + std::to_string(bp));
    return lines;
}

std::vector<std::string> handleUpd(Store &storePtr, Journal &journal, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!expectArgs(args, 2, 2)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    const std::string &fileId = args[0];
    if (!validName(fileId)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    Record *rec = storePtr.find(fileId);
    if (rec == NULL) {
        lines.push_back("ERR DOMAIN");
        return lines;
    }
    long long covered = parseBounded(args[1], 0, rec->total);
    if (covered < 0) {
        lines.push_back("ERR ARG");
        return lines;
    }
    pushEntry(journal, "UPD", fileId, rec);
    rec->covered = covered;
    lines.push_back("OK UPD " + fileId + " " + std::to_string(coverageBp(rec->total, covered)));
    return lines;
}

std::vector<std::string> handleDel(Store &storePtr, Journal &journal, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!expectArgs(args, 1, 1)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    const std::string &fileId = args[0];
    if (!validName(fileId)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    Record *rec = storePtr.remove(fileId);
    if (rec == NULL) {
        lines.push_back("ERR DOMAIN");
        return lines;
    }
    pushEntry(journal, "DEL", fileId, rec);
    delete rec;
    lines.push_back("OK DEL " + fileId);
    return lines;
}
