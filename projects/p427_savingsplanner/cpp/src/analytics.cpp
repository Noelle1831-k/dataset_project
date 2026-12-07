#include "app.hpp"

long long progress_bps(long long balance, long long target) {
    if (target <= 0) {
        if (balance > 0) {
            return PROGRESS_CAP;
        }
        return 0;
    }
    long long raw = (balance * 10000LL) / target;
    if (raw > PROGRESS_CAP) {
        return PROGRESS_CAP;
    }
    return raw;
}

std::vector<std::string> report_lines(Store &store) {
    int accounts = store.count();
    long long total_balance = 0;
    long long total_target = 0;
    store.totals(total_balance, total_target);
    long long met = 0;
    long long sum_bps = 0;
    std::map<std::string, Account>::iterator it = store.accounts.begin();
    while (it != store.accounts.end()) {
        Account &acc = it->second;
        sum_bps += progress_bps(acc.balance, acc.target);
        if (acc.target > 0 && acc.balance >= acc.target) {
            met += 1;
        }
        ++it;
    }
    long long bps = 0;
    if (accounts > 0) {
        bps = sum_bps / accounts;
    }
    std::vector<std::string> lines;
    lines.push_back("REPORT accounts=" + std::to_string(accounts) + " balance="
                    + std::to_string(total_balance) + " target="
                    + std::to_string(total_target) + " met=" + std::to_string(met)
                    + " bps=" + std::to_string(bps));
    return lines;
}

std::vector<std::string> stats_lines(Store &store) {
    std::vector<long long> values = store.balances();
    std::size_t n = values.size();
    std::vector<std::string> lines;
    if (n == 0) {
        lines.push_back("STATS n=0 min=0 max=0 mean=0 median=0");
        return lines;
    }
    long long total = 0;
    for (std::size_t i = 0; i < n; i += 1) {
        total += values[i];
    }
    long long mean = total / static_cast<long long>(n);
    std::size_t mid = n / 2;
    long long median = 0;
    if (n % 2 == 1) {
        median = values[mid];
    } else {
        median = (values[mid - 1] + values[mid]) / 2;
    }
    lines.push_back("STATS n=" + std::to_string(n) + " min=" + std::to_string(values[0])
                    + " max=" + std::to_string(values[n - 1]) + " mean="
                    + std::to_string(mean) + " median=" + std::to_string(median));
    return lines;
}
