#include "app.hpp"

std::vector<std::string> do_add(State &state, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int fid = 0;
    int parent = 0;
    long long size = 0;
    long long files = 0;
    if (!parse_id(args[0], fid) || !parse_parent(args[1], parent) ||
        !parse_nonneg(args[3], size) || !parse_nonneg(args[4], files)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    if (!valid_name(args[2])) {
        return std::vector<std::string>{"ERR ARG"};
    }
    if (static_cast<int>(state.folders.size()) >= MAX_FOLDERS) {
        return std::vector<std::string>{"ERR LIMIT"};
    }
    if (find_folder(state, fid) != nullptr) {
        return std::vector<std::string>{"ERR DUP_ID"};
    }
    if (parent != 0 && find_folder(state, parent) == nullptr) {
        return std::vector<std::string>{"ERR PARENT"};
    }
    Folder folder_record;
    folder_record.id = fid;
    folder_record.parent = parent;
    folder_record.name = args[2];
    folder_record.size = size;
    folder_record.files = files;
    std::string path = folder_path(state, folder_record);
    if (path_exists(state, path) != nullptr) {
        return std::vector<std::string>{"ERR DUP_PATH"};
    }
    insert_folder(state, folder_record);
    HistoryEntry entry;
    entry.kind = "ADD";
    entry.ids.push_back(fid);
    record(state, entry);
    return std::vector<std::string>{"OK ADD " + std::to_string(fid) + " " + path};
}

std::vector<std::string> do_update(State &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int fid = 0;
    long long size = 0;
    long long files = 0;
    if (!parse_id(args[0], fid) || !parse_nonneg(args[1], size) || !parse_nonneg(args[2], files)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    Folder *folder = find_folder(state, fid);
    if (folder == nullptr) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    HistoryEntry entry;
    entry.kind = "UPD";
    entry.id = fid;
    entry.size = folder->size;
    entry.files = folder->files;
    record(state, entry);
    folder->size = size;
    folder->files = files;
    Totals totals = subtree_totals(state);
    int at = folder_index(state, fid);
    return std::vector<std::string>{"OK UPD " + std::to_string(fid) + " " + std::to_string(totals.size[at])};
}

std::vector<std::string> do_delete(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int fid = 0;
    if (!parse_id(args[0], fid)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    Folder *folder = find_folder(state, fid);
    if (folder == nullptr) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    std::vector<Folder> snapshot;
    snapshot.push_back(*folder);
    std::vector<Folder> below = descendant_rows(state, fid);
    for (std::size_t i = 0; i < below.size(); i += 1) {
        snapshot.push_back(below[i]);
    }
    for (std::size_t i = snapshot.size(); i > 0; i -= 1) {
        remove_folder(state, snapshot[i - 1].id);
    }
    HistoryEntry entry;
    entry.kind = "DEL";
    entry.records = snapshot;
    record(state, entry);
    return std::vector<std::string>{"OK DEL " + std::to_string(fid) + " " + std::to_string(snapshot.size())};
}
