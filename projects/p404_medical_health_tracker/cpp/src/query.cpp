#include "app.hpp"

namespace app {

std::string formatRecord(const Record &record) {
    return "REC " + std::to_string(record.id) + " " +
           std::to_string(record.date) + " " +
           std::to_string(record.steps) + " " +
           std::to_string(record.sleep) + " " +
           std::to_string(record.calories) + " " +
           std::to_string(record.stress) + " " +
           std::to_string(record.score());
}

std::vector<Record> selectRange(const State &state, long long start,
                                long long end) {
    std::vector<Record> chosen;
    for (const Record &record : state.allRecords()) {
        if (record.date < start || record.date > end) {
            continue;
        }
        chosen.push_back(record);
    }
    std::sort(chosen.begin(), chosen.end(),
              [](const Record &left, const Record &right) {
                  if (left.date != right.date) {
                      return left.date < right.date;
                  }
                  return left.id < right.id;
              });
    return chosen;
}

std::vector<std::string> cmdList(State &state,
                                 const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR ARG"};
    }
    long long start = 0;
    long long end = 0;
    if (!parseDate(args[0], start) || !parseDate(args[1], end)) {
        return {"ERR DATE"};
    }
    if (start > end) {
        return {"ERR RANGE"};
    }
    std::vector<Record> rows = selectRange(state, start, end);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(rows.size()));
    for (const Record &record : rows) {
        lines.push_back(formatRecord(record));
    }
    return lines;
}

}
