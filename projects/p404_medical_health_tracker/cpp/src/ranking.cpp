#include "app.hpp"

namespace app {

long long metricValue(const Record &record, const std::string &metric) {
    if (metric == "score") {
        return record.score();
    }
    if (metric == "sleep") {
        return record.sleep;
    }
    if (metric == "calories") {
        return record.calories;
    }
    if (metric == "stress") {
        return record.stress;
    }
    return record.steps;
}

std::vector<std::string> cmdRank(
        State &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR ARG"};
    }
    long long limit = 0;
    if (!parseInteger(args[0], limit) ||
        limit < 1LL || limit > 1000000000LL) {
        return {"ERR ARG"};
    }
    std::string metric = args[1];
    if (metric != "steps" && metric != "sleep" && metric != "calories" &&
        metric != "stress" && metric != "score") {
        return {"ERR ARG"};
    }
    std::vector<Record> rows = state.allRecords();
    std::sort(rows.begin(), rows.end(),
              [&metric](const Record &left, const Record &right) {
                  long long leftValue = metricValue(left, metric);
                  long long rightValue = metricValue(right, metric);
                  if (leftValue != rightValue) {
                      return leftValue > rightValue;
                  }
                  return left.id < right.id;
              });
    std::size_t chosen = rows.size();
    if (limit < static_cast<long long>(chosen)) {
        chosen = static_cast<std::size_t>(limit);
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(chosen));
    for (std::size_t i = 0; i < chosen; ++i) {
        const Record &record = rows[i];
        lines.push_back("TOP " + std::to_string(i + 1) + " " +
                        std::to_string(record.id) + " " +
                        std::to_string(metricValue(record, metric)));
    }
    return lines;
}

}
