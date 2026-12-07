#include "common.hpp"
using namespace std;
using namespace engine;

int engine::compareRecords(const MediaFile &left, const MediaFile &right,
                           const string &sortKey, const string &order) {
    string leftText;
    string rightText;
    i64 leftNumber = 0;
    i64 rightNumber = 0;
    bool numeric = sortKey == "size";
    if (numeric) {
        leftNumber = left.size;
        rightNumber = right.size;
    } else if (sortKey == "kind") {
        leftText = left.kind;
        rightText = right.kind;
    } else if (sortKey == "name") {
        leftText = left.name;
        rightText = right.name;
    } else {
        leftText = left.fid;
        rightText = right.fid;
    }
    int primary = 0;
    if (numeric) {
        primary = leftNumber < rightNumber ? -1 : (leftNumber > rightNumber ? 1 : 0);
    } else {
        primary = leftText < rightText ? -1 : (leftText > rightText ? 1 : 0);
    }
    if (primary != 0) {
        return order == "asc" ? primary : -primary;
    }
    if (left.fid == right.fid) {
        return 0;
    }
    return left.fid < right.fid ? -1 : 1;
}

ScanResult engine::scan(const vector<MediaFile> &records, const string &kind,
                        i64 minSize, i64 maxSize, const string &folder,
                        const string &sortKey, const string &order, size_t limit) {
    ScanResult result;
    vector<MediaFile> matched;
    for (const MediaFile &record : records) {
        if (kind != "all" && record.kind != kind) {
            continue;
        }
        if (folder != "all" && record.folder != folder) {
            continue;
        }
        if (record.size < minSize || record.size > maxSize) {
            continue;
        }
        matched.push_back(record);
    }
    sort(matched.begin(), matched.end(), [&](const MediaFile &left, const MediaFile &right) {
        return compareRecords(left, right, sortKey, order) < 0;
    });
    result.total = matched.size();
    size_t shown = min(limit, matched.size());
    for (size_t index = 0; index < shown; index += 1) {
        result.rows.push_back(matched[index]);
    }
    return result;
}

vector<string> engine::renderResult(const vector<MediaFile> &rows, size_t total) {
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(rows.size()) +
                    " total=" + to_string(total));
    for (const MediaFile &record : rows) {
        lines.push_back("FILE id=" + record.fid + " name=" + record.name +
                        " kind=" + record.kind + " size=" + to_string(record.size) +
                        " folder=" + record.folder);
    }
    return lines;
}
