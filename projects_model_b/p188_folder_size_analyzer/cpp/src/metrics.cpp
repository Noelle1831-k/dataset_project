#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Report met_report(const Registry& registry) {
    Report report;
    vector<Folder> items = reg_entries(registry, nullptr);
    report.count = static_cast<i64>(items.size());
    report.total_bytes = reg_total_bytes(registry);
    report.total_files = reg_total_files(registry);
    if (report.count > 0) {
        report.mean = report.total_bytes / report.count;
        vector<i64> sizes;
        for (const Folder& folder : items) {
            sizes.push_back(folder.size);
        }
        sort(sizes.begin(), sizes.end());
        report.median = sizes[static_cast<std::size_t>((report.count - 1) / 2)];
        const Folder* top = nullptr;
        for (const Folder& folder : items) {
            if (top == nullptr || folder.size > top->size ||
                (folder.size == top->size && folder.fid < top->fid)) {
                top = &folder;
            }
        }
        report.max_id = top->fid;
        report.max_bytes = top->size;
    }
    for (const Folder& folder : items) {
        if (dom_alerting(folder)) {
            ++report.big;
        }
    }
    return report;
}

vector<string> met_render_filter(const vector<Folder>& rows,
                                 const Registry& registry) {
    vector<string> lines;
    ostringstream head;
    head << "OK FILTER matched=" << rows.size();
    lines.push_back(head.str());
    for (const Folder& folder : rows) {
        ostringstream line;
        line << "F id=" << folder.fid << " size=" << folder.size
             << " files=" << folder.files << " parent=" << folder.parent;
        lines.push_back(line.str());
    }
    (void)registry;
    return lines;
}

vector<string> met_render_leaderboard(const vector<Ranked>& ranked, i64 limit) {
    vector<string> lines;
    ostringstream head;
    head << "OK LEADERBOARD k=" << limit << " returned=" << ranked.size();
    lines.push_back(head.str());
    for (const Ranked& entry : ranked) {
        ostringstream line;
        line << "L rank=" << entry.rank << " id=" << entry.folder.fid
             << " size=" << entry.folder.size << " files=" << entry.folder.files
             << " share_bp=" << entry.share;
        lines.push_back(line.str());
    }
    return lines;
}

vector<string> met_render_report(const Registry& registry) {
    const Report report = met_report(registry);
    ostringstream line;
    line << "OK REPORT count=" << report.count << " bytes=" << report.total_bytes
         << " files=" << report.total_files << " mean_bytes=" << report.mean
         << " median_bytes=" << report.median << " max_id=" << report.max_id
         << " max_bytes=" << report.max_bytes << " big=" << report.big;
    return vector<string>{line.str()};
}

vector<string> met_render_inspect(const Folder& folder, const Registry& registry) {
    i64 children = 0;
    i64 bytes = 0;
    reg_child_stats(registry, folder.fid, children, bytes);
    const i64 depth = dom_depth(registry, folder.parent);
    ostringstream line;
    line << "OK INSPECT id=" << folder.fid << " size=" << folder.size
         << " files=" << folder.files << " parent=" << folder.parent
         << " children=" << children << " child_bytes=" << bytes
         << " depth=" << depth;
    return vector<string>{line.str()};
}

}  // namespace engine
