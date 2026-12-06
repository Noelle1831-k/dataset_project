#include "app.hpp"

long long median_of(const std::vector<long long> &values) {
    size_t n = values.size();
    if (n == 0) {
        return 0;
    }
    size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    long long pair = values[mid - 1] + values[mid];
    return pair / 2;
}

std::vector<long long> summarize(const std::vector<Receipt> &items) {
    std::vector<long long> values;
    for (size_t i = 0; i < items.size(); ++i) {
        values.push_back(items[i].amount);
    }
    std::sort(values.begin(), values.end());
    std::vector<long long> stats(6, 0);
    long long count = (long long)values.size();
    if (count == 0) {
        return stats;
    }
    long long total = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        total += values[i];
    }
    stats[0] = count;
    stats[1] = total;
    stats[2] = total / count;
    stats[3] = median_of(values);
    stats[4] = values.front();
    stats[5] = values.back();
    return stats;
}

std::vector<std::string> handle_stat(const Store &store,
                                     const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 3) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string category;
    if (!parse_category(args[0], true, category)) {
        lines.push_back("ERR NAME");
        return lines;
    }
    long long date_lo = 0;
    if (!parse_date(args[1], date_lo)) {
        lines.push_back("ERR DATE");
        return lines;
    }
    long long date_hi = 0;
    if (!parse_date(args[2], date_hi)) {
        lines.push_back("ERR DATE");
        return lines;
    }
    if (date_lo > date_hi) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    std::vector<Receipt> items = scan(store, category, date_lo, date_hi,
                                      0, MAX_AMOUNT);
    std::vector<long long> stats = summarize(items);
    std::string line = "STAT";
    for (size_t i = 0; i < stats.size(); ++i) {
        line += " " + std::to_string(stats[i]);
    }
    lines.push_back(line);
    return lines;
}
