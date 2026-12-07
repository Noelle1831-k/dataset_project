#include "app.hpp"

namespace dsx {

long long truncDiv(long long numer, long long denom) {
    if (denom <= 0) {
        return 0;
    }
    bool negative = numer < 0;
    long long magnitude = negative ? -numer : numer;
    long long quotient = magnitude / denom;
    if (negative) {
        return -quotient;
    }
    return quotient;
}

std::string formatScaled(long long units) {
    bool negative = units < 0;
    long long magnitude = negative ? -units : units;
    long long whole = magnitude / 100;
    long long frac = magnitude % 100;
    std::string text = std::to_string(whole) + ".";
    if (frac < 10) {
        text += "0";
    }
    text += std::to_string(frac);
    if (negative) {
        return "-" + text;
    }
    return text;
}

Summary computeSummary(const std::vector<int> &values) {
    Summary stats;
    if (values.empty()) {
        return stats;
    }
    std::vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    std::size_t count = ordered.size();
    long long total = 0;
    for (std::size_t index = 0; index < count; index += 1) {
        total += ordered[index];
    }
    stats.count = static_cast<long long>(count);
    stats.sum = total;
    stats.minimum = ordered.front();
    stats.maximum = ordered.back();
    stats.mean = truncDiv(total * 100, static_cast<long long>(count));
    if (count % 2 == 1) {
        stats.median = static_cast<long long>(ordered[count / 2]) * 100;
    } else {
        long long left = ordered[count / 2 - 1];
        long long right = ordered[count / 2];
        stats.median = (left + right) * 50;
    }
    std::map<int, int> counts;
    for (std::size_t index = 0; index < count; index += 1) {
        int value = ordered[index];
        std::map<int, int>::iterator it = counts.find(value);
        if (it == counts.end()) {
            counts[value] = 1;
        } else {
            it->second += 1;
        }
    }
    long long mode = ordered[0];
    int best = 0;
    for (std::size_t index = 0; index < count; index += 1) {
        int value = ordered[index];
        int hits = counts[value];
        if (hits > best) {
            best = hits;
            mode = value;
        }
    }
    stats.mode = mode;
    stats.range = stats.maximum - stats.minimum;
    return stats;
}

std::string doSummary(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    const std::string &name = tokens[1];
    if (!isIdent(name)) {
        return "ERR BAD_ARG";
    }
    Dataset *dataset = store.find(name);
    if (dataset == nullptr) {
        return "ERR NO_DS";
    }
    if (dataset->size() == 0) {
        return "ERR NO_DATA";
    }
    std::vector<int> values;
    for (std::size_t index = 0; index < dataset->records.size(); index += 1) {
        values.push_back(dataset->records[index].value);
    }
    Summary stats = computeSummary(values);
    return "OK SUMMARY " + name + " count=" + std::to_string(stats.count) +
           " sum=" + std::to_string(stats.sum) +
           " min=" + std::to_string(stats.minimum) +
           " max=" + std::to_string(stats.maximum) +
           " mean=" + formatScaled(stats.mean) +
           " median=" + formatScaled(stats.median) +
           " mode=" + std::to_string(stats.mode) +
           " range=" + std::to_string(stats.range);
}

namespace {

bool groupLess(const std::pair<std::string, int> &left,
               const std::pair<std::string, int> &right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}

}  // namespace

std::string doGroups(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    const std::string &name = tokens[1];
    if (!isIdent(name)) {
        return "ERR BAD_ARG";
    }
    Dataset *dataset = store.find(name);
    if (dataset == nullptr) {
        return "ERR NO_DS";
    }
    long long total = static_cast<long long>(dataset->size());
    if (total == 0) {
        return "ERR NO_DATA";
    }
    std::map<std::string, int> counts;
    for (std::size_t index = 0; index < dataset->records.size(); index += 1) {
        const std::string &group = dataset->records[index].group;
        std::map<std::string, int>::iterator it = counts.find(group);
        if (it == counts.end()) {
            counts[group] = 1;
        } else {
            it->second += 1;
        }
    }
    std::vector<std::pair<std::string, int> > rows;
    for (std::map<std::string, int>::iterator it = counts.begin();
         it != counts.end(); ++it) {
        rows.push_back(std::make_pair(it->first, it->second));
    }
    std::sort(rows.begin(), rows.end(), groupLess);
    std::string output = "OK GROUPS " + std::to_string(rows.size());
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        long long hits = rows[index].second;
        long long percent = hits * 10000 / total;
        output += "\nGROUP " + rows[index].first + " " +
                  std::to_string(hits) + " " + std::to_string(percent);
    }
    output += "\nEND";
    return output;
}

}  // namespace dsx
