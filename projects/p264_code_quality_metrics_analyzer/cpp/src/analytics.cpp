#include "app.hpp"

static int clamp_value(int value, int ceiling) {
    return value < ceiling ? value : ceiling;
}

int complexity_points(int cx) {
    return 10000 - clamp_value(cx * 100, SCORE_SPAN);
}

int duplication_points(int dup) {
    return 10000 - clamp_value(dup, SCORE_SPAN);
}

int coverage_points(int cov) {
    return clamp_value(cov, SCORE_SPAN);
}

int style_points(int style) {
    return 10000 - clamp_value(style * 250, SCORE_SPAN);
}

int calc_score(const Item &item) {
    int total = complexity_points(item.cx) + duplication_points(item.dup);
    total += coverage_points(item.cov) + style_points(item.style);
    return total / 4;
}

std::string grade_of(int score) {
    if (score >= 8500) {
        return "A";
    }
    if (score >= 7000) {
        return "B";
    }
    if (score >= 5500) {
        return "C";
    }
    if (score >= 4000) {
        return "D";
    }
    return "F";
}

std::vector<std::string> flags_of(const Item &item) {
    std::vector<std::string> flags;
    if (item.cx > 20) {
        flags.push_back("COMPLEXITY_HIGH");
    }
    if (item.dup > 3000) {
        flags.push_back("DUP_HIGH");
    }
    if (item.cov < 6000) {
        flags.push_back("COVERAGE_LOW");
    }
    if (item.style > 12) {
        flags.push_back("STYLE_DEBT");
    }
    std::sort(flags.begin(), flags.end());
    return flags;
}

std::string flags_text(const Item &item) {
    std::vector<std::string> flags = flags_of(item);
    if (flags.empty()) {
        return "NONE";
    }
    std::string joined;
    for (std::size_t index = 0; index < flags.size(); index += 1) {
        if (index > 0) {
            joined += ",";
        }
        joined += flags[index];
    }
    return joined;
}

int metric_value(const Item &item, const std::string &field) {
    if (field == "score") {
        return calc_score(item);
    }
    if (field == "loc") {
        return item.loc;
    }
    if (field == "cx") {
        return item.cx;
    }
    if (field == "dup") {
        return item.dup;
    }
    if (field == "cov") {
        return item.cov;
    }
    return item.style;
}

static bool value_less(int left, int right) {
    return left < right;
}

Summary summarize(const std::vector<const Item *> &items, const std::string &field) {
    Summary summary;
    summary.count = static_cast<int>(items.size());
    summary.total = 0;
    summary.mean = 0;
    summary.median = 0;
    summary.low = 0;
    summary.high = 0;
    if (items.empty()) {
        return summary;
    }
    std::vector<int> values;
    for (std::size_t index = 0; index < items.size(); index += 1) {
        values.push_back(metric_value(*items[index], field));
    }
    std::sort(values.begin(), values.end(), value_less);
    for (std::size_t index = 0; index < values.size(); index += 1) {
        summary.total += values[index];
    }
    summary.mean = summary.total / summary.count;
    int middle = summary.count / 2;
    if (summary.count % 2 == 0) {
        summary.median = (values[static_cast<std::size_t>(middle - 1)] + values[static_cast<std::size_t>(middle)]) / 2;
    } else {
        summary.median = values[static_cast<std::size_t>(middle)];
    }
    summary.low = values.front();
    summary.high = values.back();
    return summary;
}

std::string format_stats(const std::string &field, const std::vector<const Item *> &items) {
    Summary summary = summarize(items, field);
    std::string line = "STATS " + field;
    line += " count=" + std::to_string(summary.count);
    line += " sum=" + std::to_string(summary.total);
    line += " mean=" + std::to_string(summary.mean);
    line += " median=" + std::to_string(summary.median);
    line += " min=" + std::to_string(summary.low);
    line += " max=" + std::to_string(summary.high);
    return line;
}

std::string format_report(const std::vector<const Item *> &items) {
    if (items.empty()) {
        return "REPORT count=0 mean_score=0 gradeA=0 gradeB=0 gradeC=0 gradeD=0 gradeF=0 worst=NONE best=NONE";
    }
    int count = static_cast<int>(items.size());
    int tally[5] = {0, 0, 0, 0, 0};
    long long total = 0;
    for (std::size_t index = 0; index < items.size(); index += 1) {
        int score = calc_score(*items[index]);
        total += score;
        std::string grade = grade_of(score);
        if (grade == "A") {
            tally[0] += 1;
        } else if (grade == "B") {
            tally[1] += 1;
        } else if (grade == "C") {
            tally[2] += 1;
        } else if (grade == "D") {
            tally[3] += 1;
        } else {
            tally[4] += 1;
        }
    }
    std::vector<const Item *> ordered = rank_items(items, MAX_MODULES);
    std::string best = ordered.front()->ident;
    std::string worst = ordered.back()->ident;
    std::string line = "REPORT count=" + std::to_string(count);
    line += " mean_score=" + std::to_string(static_cast<int>(total / count));
    line += " gradeA=" + std::to_string(tally[0]);
    line += " gradeB=" + std::to_string(tally[1]);
    line += " gradeC=" + std::to_string(tally[2]);
    line += " gradeD=" + std::to_string(tally[3]);
    line += " gradeF=" + std::to_string(tally[4]);
    line += " worst=" + worst + " best=" + best;
    return line;
}
