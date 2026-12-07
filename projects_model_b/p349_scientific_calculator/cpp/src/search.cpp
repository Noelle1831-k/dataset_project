#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
FilterCriteria::FilterCriteria()
    : hasMin(false), hasMax(false), hasBand(false), minimum(0), maximum(0), band("") {}

FilterCriteria parseFilters(const vector<string> &parts) {
    FilterCriteria criteria;
    for (const string &part : parts) {
        size_t equal = part.find('=');
        if (equal == string::npos) throw EngineError("SYNTAX");
        string key = part.substr(0, equal);
        string value = part.substr(equal + 1);
        if (key == "min") {
            if (criteria.hasMin) throw EngineError("ARG");
            criteria.minimum = parseIntStrict(value);
            criteria.hasMin = true;
        } else if (key == "max") {
            if (criteria.hasMax) throw EngineError("ARG");
            criteria.maximum = parseIntStrict(value);
            criteria.hasMax = true;
        } else if (key == "band") {
            if (criteria.hasBand) throw EngineError("ARG");
            criteria.band = value;
            criteria.hasBand = true;
        } else {
            throw EngineError("ARG");
        }
    }
    if (criteria.hasMin && criteria.hasMax && criteria.minimum > criteria.maximum) {
        throw EngineError("ARG");
    }
    return criteria;
}

vector<Calculation> filterCalculations(const vector<Calculation> &records,
                                       const FilterCriteria &criteria) {
    vector<Calculation> selected;
    for (const Calculation &calc : records) {
        if (criteria.hasMin && calc.value < criteria.minimum) continue;
        if (criteria.hasMax && calc.value > criteria.maximum) continue;
        if (criteria.hasBand && calc.band != criteria.band) continue;
        selected.push_back(calc);
    }
    sort(selected.begin(), selected.end(), [](const Calculation &left,
                                               const Calculation &right) {
        if (left.value != right.value) return left.value < right.value;
        return left.calcId < right.calcId;
    });
    return selected;
}

vector<Calculation> leaderboard(const vector<Calculation> &records, i64 limit) {
    if (limit <= 0) throw EngineError("RANGE");
    vector<Calculation> ranked = records;
    sort(ranked.begin(), ranked.end(), [](const Calculation &left,
                                           const Calculation &right) {
        if (left.value != right.value) return left.value > right.value;
        return left.calcId < right.calcId;
    });
    if (limit < static_cast<i64>(ranked.size())) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

string formatIds(const vector<Calculation> &records) {
    if (records.empty()) return "-";
    string text;
    for (size_t index = 0; index < records.size(); ++index) {
        if (index != 0) text += ",";
        text += records[index].calcId;
    }
    return text;
}

string formatRanked(const vector<Calculation> &records) {
    if (records.empty()) return "-";
    string text;
    for (size_t index = 0; index < records.size(); ++index) {
        if (index != 0) text += ",";
        text += records[index].calcId + ":" + to_string(records[index].value);
    }
    return text;
}
}  // namespace engine
