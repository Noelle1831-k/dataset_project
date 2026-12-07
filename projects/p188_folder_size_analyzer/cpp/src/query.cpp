#include "app.hpp"

std::vector<RangeRow> range_scan(State &state, long long low, long long high) {
    std::vector<RangeRow> rows;
    for (std::size_t i = 0; i < state.folders.size(); i += 1) {
        Folder &folder = state.folders[i];
        if (low <= folder.size && folder.size <= high) {
            RangeRow row;
            row.folder = folder;
            row.path = folder_path(state, folder);
            rows.push_back(row);
        }
    }
    std::stable_sort(rows.begin(), rows.end(), [](const RangeRow &left, const RangeRow &right) {
        if (left.folder.size != right.folder.size) {
            return left.folder.size > right.folder.size;
        }
        return left.path < right.path;
    });
    return rows;
}

bool stat_report(State &state, int fid, StatReport &out) {
    Folder *folder = find_folder(state, fid);
    if (folder == nullptr) {
        return false;
    }
    Totals totals = subtree_totals(state);
    int at = folder_index(state, fid);
    out.id = fid;
    out.path = folder_path(state, *folder);
    out.own = folder->size;
    out.files = folder->files;
    out.total = totals.size[at];
    out.total_files = totals.files[at];
    out.depth = folder_depth(state, *folder);
    out.children = child_count(state, fid);
    out.descendants = static_cast<int>(descendant_rows(state, fid).size());
    return true;
}
