#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
int compare_text(const string &left, const string &right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}
}  // namespace

vector<FileRecord> engine::filter_records(const vector<FileRecord> &records,
                                           i64 minimum, i64 maximum) {
    vector<FileRecord> selected;
    for (const FileRecord &record : records) {
        if (record.bps >= minimum && record.bps <= maximum) {
            selected.push_back(record);
        }
    }
    sort(selected.begin(), selected.end(), [](const FileRecord &left, const FileRecord &right) {
        if (left.bps != right.bps) {
            return left.bps > right.bps;
        }
        int path_order = compare_text(left.path, right.path);
        if (path_order != 0) {
            return path_order < 0;
        }
        return compare_text(left.file_id, right.file_id) < 0;
    });
    return selected;
}

vector<FileRecord> engine::risk_order(const vector<FileRecord> &records) {
    vector<FileRecord> ordered = records;
    sort(ordered.begin(), ordered.end(), [](const FileRecord &left, const FileRecord &right) {
        if (left.bps != right.bps) {
            return left.bps < right.bps;
        }
        int path_order = compare_text(left.path, right.path);
        if (path_order != 0) {
            return path_order < 0;
        }
        return compare_text(left.file_id, right.file_id) < 0;
    });
    return ordered;
}

vector<FileRecord> engine::top_k(const vector<FileRecord> &records, size_t k) {
    vector<FileRecord> ordered = risk_order(records);
    if (k < ordered.size()) {
        ordered.resize(k);
    }
    return ordered;
}

vector<string> engine::format_filter(const vector<FileRecord> &records) {
    vector<string> lines;
    lines.push_back("RESULT " + to_string(records.size()));
    for (const FileRecord &record : records) {
        lines.push_back(record.file_id + " " + record.path + " " +
                        to_string(record.bps) + " " + record.heat);
    }
    return lines;
}

vector<string> engine::format_leaderboard(const vector<FileRecord> &records) {
    vector<string> lines;
    lines.push_back("LEADERBOARD " + to_string(records.size()));
    size_t rank = 1;
    for (const FileRecord &record : records) {
        lines.push_back(to_string(rank) + " " + record.file_id + " " + record.path + " " +
                        to_string(record.bps) + " " + record.heat);
        ++rank;
    }
    return lines;
}
