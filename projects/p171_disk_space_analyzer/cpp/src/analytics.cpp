#include "app.hpp"

#include <algorithm>
#include <map>
#include <string>
#include <vector>

long long medianSize(std::vector<long long> sizes) {
    if (sizes.empty()) {
        return 0;
    }
    std::sort(sizes.begin(), sizes.end());
    std::size_t n = sizes.size();
    if (n % 2 == 1) {
        return sizes[n / 2];
    }
    return (sizes[n / 2 - 1] + sizes[n / 2]) / 2;
}

std::string statsLine(const Store &store) {
    std::vector<Entry> rows = store.live();
    long long total = 0;
    long long maximum = 0;
    std::vector<long long> sizes;
    std::map<std::string, int> folders;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Entry &entry = rows[i];
        total += entry.size;
        sizes.push_back(entry.size);
        if (entry.size > maximum) {
            maximum = entry.size;
        }
        folders[entry.folder] += 1;
    }
    long long count = static_cast<long long>(rows.size());
    long long mean = 0;
    if (count > 0) {
        mean = total / count;
    }
    long long median = medianSize(sizes);
    return "OK " + std::to_string(total) + " " + std::to_string(count) + " " +
           std::to_string(maximum) + " " + std::to_string(mean) + " " +
           std::to_string(median) + " " + std::to_string(folders.size());
}

std::vector<DirRow> groupDirs(const Store &store) {
    std::map<std::string, std::pair<int, long long>> groups;
    std::vector<Entry> rows = store.live();
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Entry &entry = rows[i];
        std::pair<int, long long> &slot = groups[entry.folder];
        slot.first += 1;
        slot.second += entry.size;
    }
    std::vector<DirRow> report;
    for (std::map<std::string, std::pair<int, long long>>::iterator it = groups.begin();
         it != groups.end(); ++it) {
        long long avg = 0;
        if (it->second.first > 0) {
            avg = it->second.second / it->second.first;
        }
        DirRow row{it->first, it->second.first, it->second.second, avg};
        report.push_back(row);
    }
    std::sort(report.begin(), report.end(), [](const DirRow &a, const DirRow &b) {
        if (a.total != b.total) {
            return a.total > b.total;
        }
        return a.folder < b.folder;
    });
    return report;
}

std::vector<std::string> dirsLines(const Store &store) {
    std::vector<DirRow> report = groupDirs(store);
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(report.size()));
    for (std::size_t i = 0; i < report.size(); ++i) {
        const DirRow &row = report[i];
        lines.push_back(row.folder + " " + std::to_string(row.count) + " " +
                        std::to_string(row.total) + " " + std::to_string(row.avg));
    }
    return lines;
}
