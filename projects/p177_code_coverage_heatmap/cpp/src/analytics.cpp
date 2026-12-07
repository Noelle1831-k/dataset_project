#include "app.hpp"

#include <algorithm>

static void collectBp(Store &storePtr, const std::string &module, std::vector<long long> &values, long long &total, long long &covered) {
    std::vector<std::string> ids = moduleIds(storePtr, module);
    for (size_t i = 0; i < ids.size(); ++i) {
        Record *rec = storePtr.find(ids[i]);
        if (rec == NULL) {
            continue;
        }
        values.push_back(recordBp(*rec));
        total += rec->total;
        covered += rec->covered;
    }
    std::sort(values.begin(), values.end());
}

std::vector<std::string> handleStats(Store &storePtr, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!expectArgs(args, 0, 1)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string module;
    if (!parseModule(args, 0, module)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::vector<long long> values;
    long long total = 0;
    long long covered = 0;
    collectBp(storePtr, module, values, total, covered);
    long long count = (long long)values.size();
    long long meanBp = 0;
    long long medianBp = 0;
    long long minBp = 0;
    long long maxBp = 0;
    long long low = 0;
    if (count > 0) {
        long long sum = 0;
        for (size_t i = 0; i < values.size(); ++i) {
            sum += values[i];
        }
        meanBp = sum / count;
        minBp = values[0];
        maxBp = values[values.size() - 1];
        long long middle = count / 2;
        if (count % 2 == 1) {
            medianBp = values[(size_t)middle];
        } else {
            medianBp = (values[(size_t)middle - 1] + values[(size_t)middle]) / 2;
        }
        for (size_t i = 0; i < values.size(); ++i) {
            if (values[i] < 5000) {
                low += 1;
            }
        }
    }
    std::string text = "STATS files=" + std::to_string(count) + " total=" + std::to_string(total);
    text += " covered=" + std::to_string(covered) + " mean_bp=" + std::to_string(meanBp);
    text += " median_bp=" + std::to_string(medianBp) + " min_bp=" + std::to_string(minBp);
    text += " max_bp=" + std::to_string(maxBp) + " low=" + std::to_string(low);
    lines.push_back(text);
    return lines;
}

std::vector<std::string> handleHeat(Store &storePtr, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!expectArgs(args, 0, 1)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string module;
    if (!parseModule(args, 0, module)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::vector<std::string> ids = moduleIds(storePtr, module);
    lines.push_back("HEAT " + std::to_string(ids.size()));
    for (size_t i = 0; i < ids.size(); ++i) {
        Record *rec = storePtr.find(ids[i]);
        if (rec == NULL) {
            continue;
        }
        long long bp = recordBp(*rec);
        lines.push_back(rec->fileId + " " + bandFor(bp) + " " + std::to_string(bp));
    }
    return lines;
}
