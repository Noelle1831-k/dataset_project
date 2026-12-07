#include "app.hpp"

long long medianSize(std::vector<long long> sizes) {
    if (sizes.empty()) {
        return 0;
    }
    std::sort(sizes.begin(), sizes.end());
    int count = (int)sizes.size();
    int middle = count / 2;
    if (count % 2 == 1) {
        return sizes[middle];
    }
    long long sum = sizes[middle - 1] + sizes[middle];
    return sum / 2;
}

Lines cmdStats(Store &store, const Lines &args) {
    Lines out;
    if (args.size() > 0) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    long long count = storeCount(store);
    if (count == 0) {
        out.push_back("OK count=0 total=0 mean=0 median=0 max=0 min=0");
        return out;
    }
    long long total = storeTotal(store);
    long long mean = total / count;
    std::vector<long long> sizes = storeSizes(store);
    long long median = medianSize(sizes);
    long long largest = sizes[0];
    long long smallest = sizes[0];
    for (int i = 0; i < (int)sizes.size(); i += 1) {
        if (sizes[i] > largest) {
            largest = sizes[i];
        }
        if (sizes[i] < smallest) {
            smallest = sizes[i];
        }
    }
    out.push_back("OK count=" + std::to_string(count) + " total=" + std::to_string(total) +
                  " mean=" + std::to_string(mean) + " median=" + std::to_string(median) +
                  " max=" + std::to_string(largest) + " min=" + std::to_string(smallest));
    return out;
}

std::map<std::string, std::pair<long long, long long>> extTable(const Store &store) {
    std::map<std::string, std::pair<long long, long long>> table;
    std::vector<Record> all = storeAll(store);
    for (int i = 0; i < (int)all.size(); i += 1) {
        const std::string &ext = all[i].ext;
        std::map<std::string, std::pair<long long, long long>>::iterator it =
            table.find(ext);
        if (it == table.end()) {
            table[ext] = std::make_pair(0LL, 0LL);
            it = table.find(ext);
        }
        it->second.first += 1;
        it->second.second += all[i].size;
    }
    return table;
}

static bool extRowLess(const ExtRow &a, const ExtRow &b) {
    if (a.total != b.total) {
        return a.total > b.total;
    }
    return a.ext < b.ext;
}

std::vector<ExtRow> extRows(const Store &store) {
    std::map<std::string, std::pair<long long, long long>> table = extTable(store);
    std::vector<ExtRow> rows;
    for (std::map<std::string, std::pair<long long, long long>>::iterator it =
             table.begin();
         it != table.end();
         ++it) {
        ExtRow row;
        row.total = it->second.second;
        row.ext = it->first;
        row.count = it->second.first;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), extRowLess);
    return rows;
}

Lines cmdExt(Store &store, const Lines &args) {
    Lines out;
    if (args.size() > 0) {
        out.push_back("ERR BAD_ARG");
        return out;
    }
    std::vector<ExtRow> rows = extRows(store);
    out.push_back("OK " + std::to_string((long long)rows.size()));
    for (int i = 0; i < (int)rows.size(); i += 1) {
        out.push_back(rows[i].ext + " " + std::to_string(rows[i].count) + " " +
                      std::to_string(rows[i].total));
    }
    return out;
}

std::string summary(const Store &store) {
    long long count = storeCount(store);
    long long total = storeTotal(store);
    if (count == 0) {
        return "empty total=0";
    }
    long long average = total / count;
    return "files=" + std::to_string(count) + " total=" + std::to_string(total) +
           " avg=" + std::to_string(average);
}
