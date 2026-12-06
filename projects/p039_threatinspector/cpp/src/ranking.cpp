#include "app.hpp"

int popcount_bits(int value) {
    int bits = 0;
    int mask = value;
    while (mask > 0) {
        bits += mask & 1;
        mask >>= 1;
    }
    return bits;
}

int threat_of(const Rec &rec) {
    int weight = class_weight(rec.cls);
    int base = rec.score * weight / 100;
    int size_bonus = rec.size / 256;
    if (size_bonus > 10) {
        size_bonus = 10;
    }
    int total = base + popcount_bits(rec.flags) * 3 + size_bonus;
    if (total > 100) {
        return 100;
    }
    return total;
}

std::string verdict_of(int threat) {
    if (threat >= 85) {
        return "critical";
    }
    if (threat >= 65) {
        return "high";
    }
    if (threat >= 40) {
        return "medium";
    }
    if (threat >= 15) {
        return "low";
    }
    return "benign";
}

std::string action_of(int threat) {
    if (threat >= 85) {
        return "quarantine";
    }
    if (threat >= 65) {
        return "isolate";
    }
    if (threat >= 40) {
        return "review";
    }
    if (threat >= 15) {
        return "monitor";
    }
    return "allow";
}

struct RankRow {
    int threat;
    int score;
    std::string fid;
};

static bool rank_less(const RankRow &left, const RankRow &right) {
    if (left.threat != right.threat) {
        return left.threat > right.threat;
    }
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.fid < right.fid;
}

std::vector<std::string> cmd_top(const std::vector<std::string> &tokens,
                                 const Store &st) {
    if (!arity(tokens, 2)) {
        return error_line("ARG_COUNT");
    }
    int limit = 0;
    if (!parse_int(tokens[1], 1, 1000, limit)) {
        return error_line("BAD_INT");
    }
    std::vector<RankRow> ranked;
    for (const Rec &rec : all_records(st)) {
        RankRow row;
        row.threat = threat_of(rec);
        row.score = rec.score;
        row.fid = rec.fid;
        ranked.push_back(row);
    }
    if (ranked.empty()) {
        std::vector<std::string> empty_lines;
        empty_lines.push_back("EMPTY");
        return empty_lines;
    }
    std::sort(ranked.begin(), ranked.end(), rank_less);
    std::vector<std::string> lines;
    for (int i = 0; i < static_cast<int>(ranked.size()) && i < limit; i += 1) {
        lines.push_back("RANK " + std::to_string(i + 1) + " " + ranked[i].fid +
                        " " + std::to_string(ranked[i].threat) + " " +
                        verdict_of(ranked[i].threat));
    }
    return lines;
}
