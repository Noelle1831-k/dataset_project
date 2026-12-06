#include "app.hpp"

int median_of(std::vector<int> &scores) {
    int n = static_cast<int>(scores.size());
    int mid = n / 2;
    if (n % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

int mean_of(const std::vector<int> &scores) {
    int total = 0;
    for (int value : scores) {
        total += value;
    }
    return total / static_cast<int>(scores.size());
}

static std::vector<std::string> class_names() {
    std::vector<std::string> names;
    names.push_back("clean");
    names.push_back("pup");
    names.push_back("suspicious");
    names.push_back("malware");
    names.push_back("ransomware");
    return names;
}

std::vector<std::string> cmd_stats(const std::vector<std::string> &tokens,
                                   const Store &st) {
    if (!arity(tokens, 1)) {
        return error_line("ARG_COUNT");
    }
    std::vector<std::string> lines;
    std::vector<int> scores = all_scores(st);
    if (scores.empty()) {
        lines.push_back("STATS count=0 avg=0 median=0 max=0 min=0 quarantined=0");
    } else {
        std::sort(scores.begin(), scores.end());
        int quarantined = 0;
        for (const Rec &rec : all_records(st)) {
            if (rec.quarantined) {
                quarantined += 1;
            }
        }
        std::string line = "STATS count=" + std::to_string(scores.size());
        line += " avg=" + std::to_string(mean_of(scores));
        line += " median=" + std::to_string(median_of(scores));
        line += " max=" + std::to_string(scores.back());
        line += " min=" + std::to_string(scores.front());
        line += " quarantined=" + std::to_string(quarantined);
        lines.push_back(line);
    }
    std::vector<std::string> names = class_names();
    std::string census = "CLASS";
    for (const std::string &name : names) {
        int count = 0;
        for (const Rec &rec : all_records(st)) {
            if (rec.cls == name) {
                count += 1;
            }
        }
        census += " " + name + "=" + std::to_string(count);
    }
    lines.push_back(census);
    return lines;
}
