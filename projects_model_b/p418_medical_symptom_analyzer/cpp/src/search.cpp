#include "common.hpp"

using namespace std;
using namespace engine;

vector<Candidate> engine::rankCandidates(const Registry& registry,
                                         const set<string>& query) {
    vector<Candidate> scored;
    vector<Condition> values = registry.values();
    for (size_t i = 0; i < values.size(); ++i) {
        const Condition& cond = values[i];
        int matched = 0;
        for (size_t j = 0; j < cond.symptoms.size(); ++j) {
            if (query.count(cond.symptoms[j]) > 0) matched += 1;
        }
        if (matched == 0) continue;
        Candidate candidate;
        candidate.cond = cond;
        candidate.matched = matched;
        int coverage = (matched * 10000) / static_cast<int>(cond.symptoms.size());
        int relevance = (matched * 10000) / static_cast<int>(query.size());
        candidate.score = (coverage * 3 + relevance * 2) / 5;
        scored.push_back(candidate);
    }
    sort(scored.begin(), scored.end(), [](const Candidate& left, const Candidate& right) {
        if (left.score != right.score) return left.score > right.score;
        if (left.cond.acuity != right.cond.acuity) return left.cond.acuity > right.cond.acuity;
        if (left.cond.weight != right.cond.weight) return left.cond.weight > right.cond.weight;
        return left.cond.cid < right.cond.cid;
    });
    return scored;
}

vector<string> engine::analyze(const Registry& registry, const set<string>& query) {
    vector<Candidate> scored = rankCandidates(registry, query);
    vector<string> lines;
    string best = "NONE";
    int total = 0;
    for (size_t i = 0; i < scored.size(); ++i) {
        const Candidate& row = scored[i];
        total += row.score;
        if (i < 5) {
            ostringstream out;
            out << "DIAG " << row.cond.cid << " " << row.cond.name
                << " score=" << row.score << " matched=" << row.matched
                << " acuity=" << row.cond.acuity << " weight=" << row.cond.weight
                << " band=" << conditionBand(row.cond);
            lines.push_back(out.str());
        }
        if (best == "NONE") best = row.cond.cid;
    }
    int count = static_cast<int>(scored.size());
    int mean = count > 0 ? total / count : 0;
    ostringstream summary;
    summary << "SUMMARY candidates=" << count << " best=" << best
            << " mean_score=" << mean;
    lines.push_back(summary.str());
    return lines;
}

vector<string> engine::filterConditions(const Registry& registry, int low, int high,
                                        const string& symptom, const string& order) {
    vector<Condition> rows;
    vector<Condition> values = registry.values();
    for (size_t i = 0; i < values.size(); ++i) {
        const Condition& cond = values[i];
        if (cond.acuity < low || cond.acuity > high) continue;
        if (symptom != "*" && find(cond.symptoms.begin(), cond.symptoms.end(), symptom)
                == cond.symptoms.end()) {
            continue;
        }
        rows.push_back(cond);
    }
    sort(rows.begin(), rows.end(), [&order](const Condition& left, const Condition& right) {
        if (order == "acuity_desc") {
            if (left.acuity != right.acuity) return left.acuity > right.acuity;
            if (left.weight != right.weight) return left.weight > right.weight;
        } else if (order == "acuity_asc") {
            if (left.acuity != right.acuity) return left.acuity < right.acuity;
            if (left.weight != right.weight) return left.weight > right.weight;
        } else if (order == "weight_desc") {
            if (left.weight != right.weight) return left.weight > right.weight;
            if (left.acuity != right.acuity) return left.acuity > right.acuity;
        }
        return left.cid < right.cid;
    });
    vector<string> lines;
    ostringstream header;
    header << "FILTER count=" << rows.size() << " lo=" << low << " hi=" << high
           << " sym=" << symptom << " order=" << order;
    lines.push_back(header.str());
    for (size_t i = 0; i < rows.size(); ++i) {
        ostringstream row;
        row << "ROW " << rows[i].cid << " " << rows[i].name
            << " acuity=" << rows[i].acuity << " weight=" << rows[i].weight
            << " syms=" << rows[i].symptoms.size() << " risk=" << conditionRisk(rows[i]);
        lines.push_back(row.str());
    }
    return lines;
}
