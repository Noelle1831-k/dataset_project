#include "app.hpp"

long long truncDiv(long long num, long long den) {
    long long magnitude = num < 0 ? -num : num;
    long long quo = magnitude / den;
    return num < 0 ? -quo : quo;
}

void collectInts(const Dataset &ds, std::vector<long long> *values, int *nulls) {
    values->clear();
    int empty = 0;
    for (std::size_t ridx = 0; ridx < ds.rows.size(); ridx += 1) {
        for (std::size_t cidx = 0; cidx < ds.cols.size(); cidx += 1) {
            const std::string &raw = ds.rows[ridx].cells[cidx];
            if (raw == "NULL") {
                empty += 1;
            } else if (ds.cols[cidx].type == "int") {
                values->push_back(std::strtoll(raw.c_str(), NULL, 10));
            }
        }
    }
    *nulls = empty;
}

long long medianOf(std::vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    long long pair = values[mid - 1] + values[mid];
    return truncDiv(pair, 2);
}

std::string cmdStat(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    const std::string &name = args[0];
    if (!validName(name)) {
        return "ERR BAD_NAME";
    }
    Dataset *ds = findDs(state, name);
    if (ds == NULL) {
        return "ERR NO_DS";
    }
    std::vector<long long> values;
    int nulls = 0;
    collectInts(*ds, &values, &nulls);
    long long total = 0;
    long long smallest = 0;
    long long largest = 0;
    long long mean = 0;
    long long median = 0;
    if (!values.empty()) {
        smallest = values[0];
        largest = values[0];
        for (std::size_t idx = 0; idx < values.size(); idx += 1) {
            total += values[idx];
            if (values[idx] < smallest) {
                smallest = values[idx];
            }
            if (values[idx] > largest) {
                largest = values[idx];
            }
        }
        mean = truncDiv(total, static_cast<long long>(values.size()));
        median = medianOf(values);
    }
    long long nrows = static_cast<long long>(ds->rows.size());
    long long ncols = static_cast<long long>(ds->cols.size());
    std::string report = "OK STAT " + name + " " + std::to_string(nrows) + " " +
        std::to_string(ncols) + " " + std::to_string(nrows * ncols) + " " +
        std::to_string(nulls) + " " + std::to_string(values.size()) + " " +
        std::to_string(total) + " " + std::to_string(mean) + " " + std::to_string(median) +
        " " + std::to_string(smallest) + " " + std::to_string(largest);
    return report;
}
