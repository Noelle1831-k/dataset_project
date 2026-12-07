#include "common.hpp"
using namespace std;
using namespace engine;

static i64 median_size(vector<i64> sizes) {
    sort(sizes.begin(), sizes.end());
    const size_t middle = sizes.size() / 2;
    if (sizes.size() % 2 == 1) {
        return sizes[middle];
    }
    return (sizes[middle - 1] + sizes[middle]) / 2;
}

Summary engine::met_summary(const vector<Entry> &entries) {
    Summary summary;
    summary.entries = static_cast<i64>(entries.size());
    if (entries.empty()) {
        return summary;
    }
    vector<i64> sizes;
    const Entry *largest = nullptr;
    for (const Entry &entry : entries) {
        summary.total += entry.size;
        sizes.push_back(entry.size);
        if (largest == nullptr || entry.size > largest->size ||
            (entry.size == largest->size && entry.path < largest->path)) {
            largest = &entry;
        }
    }
    summary.mean = summary.total / summary.entries;
    summary.median = median_size(sizes);
    summary.largest = largest->path;
    return summary;
}

string engine::met_report(const Summary &summary) {
    return "OK REPORT entries=" + to_string(summary.entries) +
           " total=" + to_string(summary.total) +
           " mean=" + to_string(summary.mean) +
           " median=" + to_string(summary.median) +
           " largest=" + summary.largest;
}

vector<string> engine::met_items(const string &title, const vector<Entry> &entries) {
    vector<string> lines;
    lines.push_back("OK " + title + " count=" + to_string(entries.size()));
    for (const Entry &entry : entries) {
        lines.push_back("ITEM path=" + entry.path + " size=" + to_string(entry.size) +
                        " kind=" + entry.kind);
    }
    return lines;
}
