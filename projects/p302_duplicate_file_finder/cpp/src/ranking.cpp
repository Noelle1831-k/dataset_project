#include "app.hpp"

using namespace std;

vector<FileItem> sort_files(vector<FileItem> files) {
    sort(files.begin(), files.end(), [](const FileItem &left, const FileItem &right) {
        if (left.size != right.size) {
            return left.size > right.size;
        }
        if (left.name != right.name) {
            return left.name < right.name;
        }
        return left.id < right.id;
    });
    return files;
}

static string group_key(const FileItem &item, const string &kind) {
    if (kind == "content") {
        return to_string(item.size) + ":" + item.hash;
    }
    if (kind == "name") {
        return item.name;
    }
    return to_string(item.size);
}

vector<DuplicateGroup> group_duplicates(const vector<FileItem> &files, const string &kind) {
    map<string, vector<FileItem>> buckets;
    for (const FileItem &item : files) {
        buckets[group_key(item, kind)].push_back(item);
    }
    vector<DuplicateGroup> groups;
    for (const auto &entry : buckets) {
        if (entry.second.size() < 2) {
            continue;
        }
        ll total = 0;
        ll largest = 0;
        for (const FileItem &item : entry.second) {
            total += item.size;
            if (item.size > largest) {
                largest = item.size;
            }
        }
        DuplicateGroup group;
        group.key = entry.first;
        group.files = entry.second;
        group.wasted = total - largest;
        groups.push_back(group);
    }
    sort(groups.begin(), groups.end(), [](const DuplicateGroup &left, const DuplicateGroup &right) {
        if (left.wasted != right.wasted) {
            return left.wasted > right.wasted;
        }
        return left.key < right.key;
    });
    return groups;
}

vector<string> format_duplicates(const vector<FileItem> &files, const string &kind) {
    vector<DuplicateGroup> groups = group_duplicates(files, kind);
    ll wasted = 0;
    for (const DuplicateGroup &group : groups) {
        wasted += group.wasted;
    }
    vector<string> lines;
    lines.push_back("GROUPS " + to_string(groups.size()) + " wasted=" + to_string(wasted));
    for (const DuplicateGroup &group : groups) {
        vector<int> ids;
        for (const FileItem &item : group.files) {
            ids.push_back(item.id);
        }
        sort(ids.begin(), ids.end());
        string members = "MEMBERS";
        for (int id : ids) {
            members += " " + to_string(id);
        }
        string header = "GROUP " + group.key + " files=" + to_string(group.files.size());
        header += " wasted=" + to_string(group.wasted);
        lines.push_back(header);
        lines.push_back(members);
    }
    return lines;
}
