#include "common.hpp"

namespace engine {

i64 meanOf(const std::vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

Summary computeSummary(Registry &registry) {
    Summary summary;
    summary.total = static_cast<i64>(registry.count());
    registry.statusCounts(summary.ready, summary.deployed, summary.kia);
    registry.totals(summary.shots, summary.hits, summary.score);
    std::vector<i64> skills;
    std::vector<i64> scores;
    for (Operative *row : registry.rows()) {
        skills.push_back(row->skill);
        scores.push_back(row->score);
    }
    summary.meanSkill = meanOf(skills);
    summary.medianScore = lowerMedian(scores);
    summary.spread = spreadOf(scores);
    Operative *best = registry.bestByScore();
    summary.best = best == nullptr ? "NONE" : best->oid;
    return summary;
}

std::string renderStats(const Summary &summary) {
    std::string line = "OK STATS";
    line += " total=" + formatI64(summary.total);
    line += " ready=" + formatI64(summary.ready);
    line += " deployed=" + formatI64(summary.deployed);
    line += " kia=" + formatI64(summary.kia);
    line += " shots=" + formatI64(summary.shots);
    line += " hits=" + formatI64(summary.hits);
    line += " score=" + formatI64(summary.score);
    line += " mean_skill=" + formatI64(summary.meanSkill);
    line += " median_score=" + formatI64(summary.medianScore);
    line += " spread=" + formatI64(summary.spread);
    line += " best=" + summary.best;
    return line;
}

std::string renderQuery(const Operative &row) {
    return "OK QUERY " + row.oid + " rifle=" + row.rifle +
           " status=" + row.status + " shots=" + formatI64(row.shots) +
           " hits=" + formatI64(row.hits) + " score=" + formatI64(row.score);
}

std::string renderEngage(const std::string &oid, i64 hit, i64 points,
                         i64 total) {
    return "OK ENGAGE " + oid + " hit=" + formatI64(hit) +
           " points=" + formatI64(points) + " total=" + formatI64(total);
}

std::string renderRow(const Operative &row) {
    return "ROW " + row.oid + " " + row.status + " " + formatI64(row.skill) +
           " " + formatI64(row.score);
}

std::string renderFilterResult(size_t count) {
    return "OK FILTER " + std::to_string(count);
}

std::vector<std::string> renderHistory(const std::vector<Entry> &entries) {
    std::vector<std::string> lines;
    for (const Entry &entry : entries) {
        lines.push_back("HIST " + formatI64(entry.seq) + " " + entry.command +
                        " " + entry.arg);
    }
    return lines;
}

i64 summarizeRatio(i64 hits, i64 shots) {
    if (shots <= 0) {
        return 0;
    }
    return (hits * 10000) / shots;
}

}  // namespace engine
