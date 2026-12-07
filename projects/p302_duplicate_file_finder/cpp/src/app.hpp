#ifndef DUPLICATE_FINDER_APP_HPP
#define DUPLICATE_FINDER_APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using ll = long long;

struct FileItem {
    int id;
    std::string name;
    ll size;
    std::string hash;
    std::string dir;
};

struct HistoryAction {
    std::string kind;
    FileItem record;
};

struct DuplicateGroup {
    std::string key;
    std::vector<FileItem> files;
    ll wasted;
};

bool parse_long(const std::string &text, ll &value);
bool parse_id(const std::string &text, int &value);
bool parse_size(const std::string &text, ll &value);
bool parse_record(const std::vector<std::string> &args, FileItem &record);
bool valid_kind(const std::string &kind);

class FileStore {
public:
    std::vector<FileItem> files;
    std::map<int, std::size_t> index;
    FileItem *find(int id);
    bool insert(const FileItem &record);
    bool remove(int id, FileItem &removed);
    bool replace(const FileItem &record);
    const std::vector<FileItem> &all() const;
    std::size_t count() const;
    void clear();
};

class History {
public:
    std::vector<HistoryAction> actions;
    bool record(const std::string &kind, const FileItem &item);
    bool undo(FileStore &store, HistoryAction &action);
    std::size_t size() const;
    void clear();
};

std::string add_file(FileStore &store, History &history, const std::vector<std::string> &args);
std::string update_file(FileStore &store, History &history, const std::vector<std::string> &args);
std::string delete_file(FileStore &store, History &history, const std::vector<std::string> &args);

std::vector<FileItem> sort_files(std::vector<FileItem> files);
std::vector<DuplicateGroup> group_duplicates(const std::vector<FileItem> &files, const std::string &kind);
std::vector<std::string> format_duplicates(const std::vector<FileItem> &files, const std::string &kind);

std::vector<FileItem> scan_range(const FileStore &store, ll minimum, ll maximum);
std::vector<std::string> format_list(const FileStore &store, ll minimum, ll maximum);

ll integer_median(std::vector<ll> values);
std::vector<std::string> stats_lines(const FileStore &store);

std::vector<std::string> handle_command(FileStore &store, History &history, const std::vector<std::string> &args);
int main();

#endif
