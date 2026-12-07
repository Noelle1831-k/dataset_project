#include "app.hpp"

using namespace std;

static vector<long long> totals_of(const vector<Offer> &rows) {
    vector<long long> values;
    for (size_t i = 0; i < rows.size(); i += 1) {
        values.push_back(rows[i].total());
    }
    return values;
}

long long integer_mean(const vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    long long total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    return total / static_cast<long long>(values.size());
}

long long integer_median(const vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<long long> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t n = ordered.size();
    size_t mid = n / 2;
    if (n % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

long long mean_abs_deviation(const vector<long long> &values, long long mean) {
    if (values.empty()) {
        return 0;
    }
    long long acc = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        if (values[i] > mean) {
            acc += values[i] - mean;
        } else {
            acc += mean - values[i];
        }
    }
    return acc / static_cast<long long>(values.size());
}

long long outlier_count(const vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    long long mean = integer_mean(values);
    long long spread = mean_abs_deviation(values, mean);
    long long ceiling = mean + spread * 2;
    long long count = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        if (values[i] > ceiling) {
            count += 1;
        }
    }
    return count;
}

string top_retailer(const vector<Offer> &rows) {
    map<string, long long> counts;
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (!rows[i].buyable()) {
            continue;
        }
        counts[rows[i].retailer] += 1;
    }
    string best = "-";
    long long best_count = -1;
    map<string, long long>::iterator it = counts.begin();
    while (it != counts.end()) {
        long long n = it->second;
        string name = it->first;
        if (n > best_count) {
            best = name;
            best_count = n;
        } else if (n == best_count && name < best) {
            best = name;
        }
        ++it;
    }
    return best;
}

vector<string> report(const string &product, const vector<Offer> &all_rows,
                      const vector<Offer> &buyable_rows) {
    (void)product;
    vector<long long> values = totals_of(buyable_rows);
    long long mean = integer_mean(values);
    long long low = 0;
    long long high = 0;
    if (!values.empty()) {
        low = values[0];
        high = values[0];
        for (size_t i = 1; i < values.size(); i += 1) {
            if (values[i] < low) {
                low = values[i];
            }
            if (values[i] > high) {
                high = values[i];
            }
        }
    }
    vector<string> lines;
    lines.push_back("COUNT " + to_string(all_rows.size()));
    lines.push_back("BUYABLE " + to_string(values.size()));
    lines.push_back("MIN " + to_string(low));
    lines.push_back("MAX " + to_string(high));
    lines.push_back("MEDIAN " + to_string(integer_median(values)));
    lines.push_back("MEAN " + to_string(mean));
    lines.push_back("OUTLIERS " + to_string(outlier_count(values)));
    lines.push_back("TOP_RETAILER " + top_retailer(buyable_rows));
    return lines;
}

long long savings(long long base_total, long long best_total) {
    if (base_total <= 0) {
        return 0;
    }
    long long delta = base_total - best_total;
    if (delta < 0) {
        return 0;
    }
    return (delta * 10000) / base_total;
}
