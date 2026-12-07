#include "common.hpp"

namespace engine {

std::string errSyntax(const std::string &usage) {
  return "ERR SYNTAX " + usage;
}

std::string errBadArg(const std::string &field) {
  return "ERR BAD_ARG " + field;
}

std::string errDupId(const std::string &ident) {
  return "ERR DUP_ID " + ident;
}

std::string errNoId(const std::string &ident) {
  return "ERR NO_ID " + ident;
}

std::string errUnknown(const std::string &head) {
  return "ERR UNKNOWN_CMD " + head;
}

i64 floorBps(i64 spent, i64 limit) {
  if (limit <= 0) {
    return 0;
  }
  return (spent * FULL_BPS) / limit;
}

i64 medianOf(std::vector<i64> values) {
  if (values.empty()) {
    return 0;
  }
  std::sort(values.begin(), values.end());
  std::size_t mid = values.size() / 2;
  if (values.size() % 2 == 1) {
    return values[mid];
  }
  return (values[mid - 1] + values[mid]) / 2;
}

i64 percentile90(std::vector<i64> values) {
  if (values.empty()) {
    return 0;
  }
  std::sort(values.begin(), values.end());
  std::size_t n = values.size();
  std::size_t rank = (90 * n + 99) / 100;
  if (rank < 1) {
    rank = 1;
  }
  if (rank > n) {
    rank = n;
  }
  return values[rank - 1];
}

std::vector<std::string> buildReport(const Registry &registry, i64 alerts) {
  std::vector<Envelope> envelopes = registry.items();
  i64 limit = registry.totalLimit();
  i64 spent = registry.totalSpent();
  std::vector<std::string> lines;
  lines.push_back("SUMMARY envelopes=" + std::to_string(envelopes.size()) +
                  " limit=" + std::to_string(limit) + " spent=" + std::to_string(spent) +
                  " remaining=" + std::to_string(limit - spent) +
                  " util=" + std::to_string(floorBps(spent, limit)) +
                  " over=" + std::to_string(countOver(envelopes)) +
                  " near=" + std::to_string(registry.countStatus("NEAR")) +
                  " alerts=" + std::to_string(alerts));
  std::vector<i64> values = registry.spentValues();
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  i64 mean = values.empty() ? 0 : total / static_cast<i64>(values.size());
  lines.push_back("STATS mean=" + std::to_string(mean) +
                  " median=" + std::to_string(medianOf(values)) +
                  " p90=" + std::to_string(percentile90(values)) +
                  " max=" + std::to_string(values.empty() ? 0 : *std::max_element(values.begin(), values.end())) +
                  " min=" + std::to_string(values.empty() ? 0 : *std::min_element(values.begin(), values.end())));

  std::vector<Envelope> leaders = topK(envelopes, TOP_SIZE);
  if (leaders.empty()) {
    lines.push_back("TOP k=0");
  } else {
    for (std::size_t index = 0; index < leaders.size(); index += 1) {
      const Envelope &env = leaders[index];
      lines.push_back("TOP k=" + std::to_string(index + 1) + " id=" + env.ident +
                      " util=" + std::to_string(utilBps(env)) +
                      " spent=" + std::to_string(env.spent));
    }
  }
  return lines;
}

}  // namespace engine
