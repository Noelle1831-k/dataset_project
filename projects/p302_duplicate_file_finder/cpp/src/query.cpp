#include "app.hpp"

using namespace std;

vector<FileItem> scan_range(const FileStore &store, ll minimum, ll maximum) {
    vector<FileItem> selected;
    for (const FileItem &item : store.all()) {
        if (item.size < minimum) {
            continue;
        }
        if (item.size > maximum) {
            continue;
        }
        selected.push_back(item);
    }
    return sort_files(selected);
}

vector<string> format_list(const FileStore &store, ll minimum, ll maximum) {
    vector<FileItem> selected = scan_range(store, minimum, maximum);
    ll total = 0;
    for (const FileItem &item : selected) {
        total += item.size;
    }
    vector<string> lines;
    lines.push_back("FILES " + to_string(selected.size()) + " bytes=" + to_string(total));
    for (const FileItem &item : selected) {
        string line = "FILE " + to_string(item.id) + " " + item.name;
        line += " " + to_string(item.size) + " " + item.hash + " " + item.dir;
        lines.push_back(line);
    }
    return lines;
}
