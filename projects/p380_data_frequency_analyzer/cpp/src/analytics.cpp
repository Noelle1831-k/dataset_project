#include "app.hpp"

long long scaledCents(long long num, long long den) {
    bool negative = num < 0;
    long long amount = (negative ? -num : num) * 100 / den;
    if (negative) {
        return -amount;
    }
    return amount;
}

std::string formatCents(long long cents) {
    std::string sign = "";
    long long value = cents;
    if (cents < 0) {
        sign = "-";
        value = -cents;
    }
    long long whole = value / 100;
    int part = (int)(value % 100);
    char buffer[8];
    std::snprintf(buffer, sizeof(buffer), "%02d", part);
    return sign + std::to_string(whole) + "." + buffer;
}

void printStats(const Dataset &ds, const std::string &name) {
    std::vector<long long> values = ds.values;
    std::sort(values.begin(), values.end());
    int n = (int)values.size();
    long long total = 0;
    for (int i = 0; i < n; i += 1) {
        total += values[i];
    }
    long long meanCents = scaledCents(total, n);
    long long medianCents = 0;
    if (n % 2 == 1) {
        medianCents = values[n / 2] * 100;
    } else {
        medianCents = scaledCents(values[n / 2 - 1] + values[n / 2], 2);
    }
    std::vector<FreqRow> table;
    long long matched = 0;
    freqTable(ds, false, 0, false, 0, table, matched);
    long long mode = table[0].value;
    int modeCount = 0;
    for (int i = 0; i < (int)table.size(); i += 1) {
        if (table[i].count > modeCount) {
            mode = table[i].value;
            modeCount = table[i].count;
        }
    }
    std::cout << "STATS " << name << " n=" << n << " distinct=" << table.size();
    std::cout << " min=" << values[0] << " max=" << values[n - 1] << " sum=" << total;
    std::cout << " mean=" << formatCents(meanCents) << " median=" << formatCents(medianCents);
    std::cout << " mode=" << mode << " mode_count=" << modeCount << std::endl;
}
