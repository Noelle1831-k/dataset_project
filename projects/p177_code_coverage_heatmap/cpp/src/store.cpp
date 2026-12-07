#include "app.hpp"

#include <algorithm>

Record *Store::find(const std::string &fileId) {
    std::map<std::string, Record>::iterator it = files.find(fileId);
    if (it == files.end()) {
        return NULL;
    }
    return &it->second;
}

void Store::insert(const Record &rec) {
    files[rec.fileId] = rec;
    modules[rec.module].insert(rec.fileId);
}

Record *Store::remove(const std::string &fileId) {
    std::map<std::string, Record>::iterator it = files.find(fileId);
    if (it == files.end()) {
        return NULL;
    }
    Record snapshot = it->second;
    files.erase(it);
    std::map<std::string, std::set<std::string>>::iterator bucket = modules.find(snapshot.module);
    if (bucket != modules.end()) {
        bucket->second.erase(fileId);
        if (bucket->second.empty()) {
            modules.erase(bucket);
        }
    }
    Record *slot = new Record(snapshot);
    return slot;
}

long long coverageBp(long long total, long long covered) {
    if (total <= 0) {
        return 0;
    }
    return (covered * 10000LL) / total;
}

long long recordBp(const Record &rec) {
    return coverageBp(rec.total, rec.covered);
}

std::string bandFor(long long bp) {
    if (bp <= 0) {
        return "X";
    }
    if (bp < 2500) {
        return "L";
    }
    if (bp < 5000) {
        return "M";
    }
    if (bp < 7500) {
        return "H";
    }
    if (bp < 10000) {
        return "V";
    }
    return "F";
}

std::vector<std::string> sortedIds(const Store &store) {
    std::vector<std::string> ids;
    for (std::map<std::string, Record>::const_iterator it = store.files.begin(); it != store.files.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

std::vector<std::string> moduleIds(const Store &store, const std::string &module) {
    if (module == "*") {
        return sortedIds(store);
    }
    std::vector<std::string> ids;
    std::map<std::string, std::set<std::string>>::const_iterator it = store.modules.find(module);
    if (it == store.modules.end()) {
        return ids;
    }
    for (std::set<std::string>::const_iterator sit = it->second.begin(); sit != it->second.end(); ++sit) {
        ids.push_back(*sit);
    }
    return ids;
}

long long parsePositive(const std::string &token) {
    if (!isIntToken(token)) {
        return -1;
    }
    long long value = toInt(token);
    if (value <= 0) {
        return -1;
    }
    return value;
}

long long parseBounded(const std::string &token, long long low, long long high) {
    if (!isIntToken(token)) {
        return -1;
    }
    long long value = toInt(token);
    if (value < low || value > high) {
        return -1;
    }
    return value;
}

bool parseModule(const std::vector<std::string> &args, size_t index, std::string &out) {
    if (args.size() <= index) {
        out = "*";
        return true;
    }
    const std::string &token = args[index];
    if (token == "*") {
        out = "*";
        return true;
    }
    if (!validName(token)) {
        return false;
    }
    out = token;
    return true;
}
