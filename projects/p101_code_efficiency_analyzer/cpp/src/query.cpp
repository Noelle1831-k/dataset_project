#include "app.hpp"

namespace eff {

std::string formatRow(const Record &record) {
  char buffer[320];
  std::snprintf(buffer, sizeof(buffer), "ROW %s %s %lld %lld %lld %lld %s %s",
                record.rid.c_str(), record.name.c_str(), record.n, record.ops,
                record.space, scoreOf(record), gradeOf(record).c_str(),
                bandOf(record).c_str());
  return std::string(buffer);
}

void cmdQuery(Store &store, const std::vector<std::string> &args) {
  if (args.size() != 3) {
    printf("ERR SYNTAX\n");
    return;
  }
  const std::string &field = args[0];
  if (field != "score" && fieldOf(field).empty()) {
    printf("ERR ARG\n");
    return;
  }
  long long low = 0;
  long long high = 0;
  if (!parseInt(args[1], low) || !parseInt(args[2], high)) {
    printf("ERR ARG\n");
    return;
  }
  if (low > high) {
    printf("ERR RANGE\n");
    return;
  }
  std::vector<Record> rows = store.ordered();
  std::vector<Record> matched;
  for (std::size_t i = 0; i < rows.size(); ++i) {
    long long value = metricValue(rows[i], field);
    if (value >= low && value <= high) {
      matched.push_back(rows[i]);
    }
  }
  printf("COUNT %d\n", static_cast<int>(matched.size()));
  for (std::size_t i = 0; i < matched.size(); ++i) {
    printf("%s\n", formatRow(matched[i]).c_str());
  }
}

}  // namespace eff
