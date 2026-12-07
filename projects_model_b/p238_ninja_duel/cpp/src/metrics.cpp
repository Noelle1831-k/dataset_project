#include "common.hpp"

namespace engine {

static const std::vector<std::string> kStyles = {"blade", "shuriken", "chain"};

i64 mean_value(const std::vector<i64> &values) {
  if (values.empty()) {
    return 0;
  }
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  return total / static_cast<i64>(values.size());
}

i64 median_value(std::vector<i64> values) {
  if (values.empty()) {
    return 0;
  }
  std::sort(values.begin(), values.end());
  std::size_t count = values.size();
  if (count % 2 == 1) {
    return values[count / 2];
  }
  return (values[count / 2 - 1] + values[count / 2]) / 2;
}

i64 percentile90_value(std::vector<i64> values) {
  if (values.empty()) {
    return 0;
  }
  std::sort(values.begin(), values.end());
  std::size_t count = values.size();
  std::size_t index = std::min(count - 1, count * 9 / 10);
  return values[index];
}

std::vector<std::string> run_report(const Registry &registry,
                                    const std::map<std::string, std::string> &pairs) {
  require_pairs(pairs, {"style"}, {});
  bool filtered = pairs.count("style") != 0;
  std::string style = filtered ? decode_choice(pairs.at("style"), kStyles) : "";
  std::vector<const Ninja *> selected;
  for (const Ninja *ninja : reg_all(registry)) {
    if (!filtered || ninja->style == style) {
      selected.push_back(ninja);
    }
  }
  std::vector<i64> hps;
  i64 total_wins = 0;
  for (const Ninja *ninja : selected) {
    hps.push_back(ninja->hp);
    total_wins += ninja->wins;
  }
  i64 maximum = hps.empty() ? 0 : *std::max_element(hps.begin(), hps.end());
  i64 minimum = hps.empty() ? 0 : *std::min_element(hps.begin(), hps.end());
  std::string line = "REPORT count=" + std::to_string(selected.size()) +
                     " mean_hp=" + std::to_string(mean_value(hps)) +
                     " median_hp=" + std::to_string(median_value(hps)) +
                     " p90_hp=" + std::to_string(percentile90_value(hps)) +
                     " max_hp=" + std::to_string(maximum) +
                     " min_hp=" + std::to_string(minimum) +
                     " total_wins=" + std::to_string(total_wins);
  return {line};
}

}  // namespace engine
