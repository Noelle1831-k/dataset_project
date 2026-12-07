#include "app.hpp"

#include <algorithm>

int median_weight(const Suite &suite) {
    if (suite.cases.empty()) {
        return 0;
    }
    std::vector<int> weights;
    for (size_t i = 0; i < suite.cases.size(); i++) {
        weights.push_back(suite.cases[i].weight);
    }
    std::sort(weights.begin(), weights.end());
    int n = static_cast<int>(weights.size());
    if (n % 2 == 1) {
        return weights[n / 2];
    }
    return (weights[n / 2 - 1] + weights[n / 2]) / 2;
}

std::string op_stats(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() != 2) {
        return "ERR ARG";
    }
    Suite *suite = store_find(store, tok[0]);
    if (suite == nullptr) {
        return "ERR SUITE";
    }
    int counts[4] = {0, 0, 0, 0};
    int sumw = 0;
    for (size_t i = 0; i < suite->cases.size(); i++) {
        counts[suite->cases[i].kind] += 1;
        sumw += suite->cases[i].weight;
    }
    int n = static_cast<int>(suite->cases.size());
    int mean = 0;
    if (n > 0) {
        mean = sumw / n;
    }
    int present = 0;
    for (int i = 0; i < 4; i++) {
        if (counts[i] > 0) {
            present += 1;
        }
    }
    std::string out = "STATS " + suite->name + " " + std::to_string(n) + " " + std::to_string(sumw) + " " + std::to_string(mean);
    out += " " + std::to_string(median_weight(*suite)) + " " + std::to_string(counts[0]) + " " + std::to_string(counts[1]);
    out += " " + std::to_string(counts[2]) + " " + std::to_string(counts[3]) + " " + std::to_string(present * 2500);
    return out;
}

std::string csv_line(const Case &c) {
    std::string parts;
    for (size_t i = 0; i < c.args.size(); i++) {
        if (i > 0) {
            parts += " ";
        }
        parts += std::to_string(c.args[i]);
    }
    return c.cid + "," + kind_name(c.kind) + "," + std::to_string(c.weight) + "," + parts + "," + std::to_string(c.expected);
}

std::string json_line(const Case &c) {
    std::string nums;
    for (size_t i = 0; i < c.args.size(); i++) {
        if (i > 0) {
            nums += ",";
        }
        nums += std::to_string(c.args[i]);
    }
    return "{\"id\":\"" + c.cid + "\",\"kind\":\"" + kind_name(c.kind) + "\",\"weight\":" + std::to_string(c.weight) + ",\"args\":[" + nums + "],\"expected\":" + std::to_string(c.expected) + "}";
}

std::string op_export(Store &store, const std::vector<std::string> &tok) {
    if (tok.size() != 3) {
        return "ERR ARG";
    }
    Suite *suite = store_find(store, tok[0]);
    if (suite == nullptr) {
        return "ERR SUITE";
    }
    std::string mode = tok[2];
    if (mode != "CSV" && mode != "JSON") {
        return "ERR MODE";
    }
    std::vector<const Case *> rows = sort_cases(*suite, -1, 0);
    std::string out = "BEGIN " + mode + " " + suite->name + "\n";
    for (size_t i = 0; i < rows.size(); i++) {
        if (mode == "CSV") {
            out += csv_line(*rows[i]);
        } else {
            out += json_line(*rows[i]);
        }
        out += "\n";
    }
    out += "END " + mode + " " + std::to_string(rows.size());
    return out;
}
