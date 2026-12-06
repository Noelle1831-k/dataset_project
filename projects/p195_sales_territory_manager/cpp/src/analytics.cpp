#include "app.hpp"

namespace ana {

long long median_of(const std::vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<long long> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    std::size_t n = ordered.size();
    std::size_t mid = n / 2;
    if (n % 2 == 1) {
        return ordered[mid];
    }
    long long low = ordered[mid - 1];
    long long high = ordered[mid];
    return (low + high) / 2;
}

std::vector<std::string> stats_cmd(Store &st, const std::string &rest) {
    std::vector<std::string> tokens = prs::tokenize(rest);
    if (tokens.size() > 1) {
        return std::vector<std::string>(1, "ERR ARGS");
    }
    std::string scope = "ALL";
    std::vector<const Terr *> selected;
    if (tokens.empty()) {
        for (std::size_t i = 0; i < st.terrs.size(); i += 1) {
            selected.push_back(&st.terrs[i]);
        }
    } else {
        scope = tokens[0];
        if (!prs::valid_region(scope)) {
            return std::vector<std::string>(1, "ERR ARGS");
        }
        for (std::size_t i = 0; i < st.terrs.size(); i += 1) {
            if (st.terrs[i].region == scope) {
                selected.push_back(&st.terrs[i]);
            }
        }
    }
    if (selected.empty() && scope != "ALL") {
        return std::vector<std::string>(1, "ERR NOENT");
    }
    long long n = static_cast<long long>(selected.size());
    long long assigned = 0;
    long long sales = 0;
    long long quota = 0;
    std::vector<long long> values;
    for (std::size_t i = 0; i < selected.size(); i += 1) {
        if (!selected[i]->rep.empty()) {
            assigned += 1;
        }
        sales += selected[i]->sales;
        quota += selected[i]->quota;
        values.push_back(selected[i]->sales);
    }
    long long bps = quota > 0 ? (sales * 10000) / quota : 0;
    long long mean = n > 0 ? sales / n : 0;
    long long med = median_of(values);
    const char *labels[7] = {"TERR", "ASSIGNED", "SALES", "QUOTA", "BPS", "MEAN", "MEDIAN"};
    long long parts[7] = {n, assigned, sales, quota, bps, mean, med};
    std::string line = "STATS " + scope;
    for (int i = 0; i < 7; i += 1) {
        line += " ";
        line += labels[i];
        line += " ";
        line += std::to_string(parts[i]);
    }
    return std::vector<std::string>(1, line);
}

}
