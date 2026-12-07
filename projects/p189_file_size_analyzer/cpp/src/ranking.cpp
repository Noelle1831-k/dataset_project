#include "app.hpp"

bool recordLess(const Record &a, const Record &b) {
    if (a.size != b.size) {
        return a.size > b.size;
    }
    return a.id < b.id;
}

std::vector<Record> sortRecords(std::vector<Record> input) {
    std::sort(input.begin(), input.end(), recordLess);
    return input;
}

std::vector<Record> topK(const Store &store, long long k) {
    std::vector<Record> ordered = sortRecords(storeAll(store));
    if (k < (long long)ordered.size()) {
        std::vector<Record> sliced;
        for (long long i = 0; i < k; i += 1) {
            sliced.push_back(ordered[(int)i]);
        }
        return sliced;
    }
    return ordered;
}

Lines topLines(const Store &store, long long k) {
    std::vector<Record> selected = topK(store, k);
    Lines out;
    out.push_back("OK " + std::to_string((long long)selected.size()));
    for (int i = 0; i < (int)selected.size(); i += 1) {
        out.push_back(selected[i].id + " " + std::to_string(selected[i].size) + " " +
                      selected[i].path);
    }
    return out;
}

long long rankOf(const Store &store, const std::string &fid) {
    std::vector<Record> ordered = sortRecords(storeAll(store));
    long long position = 1;
    for (int i = 0; i < (int)ordered.size(); i += 1) {
        if (ordered[i].id == fid) {
            return position;
        }
        position += 1;
    }
    return 0;
}
