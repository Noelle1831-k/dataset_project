#include "common.hpp"

namespace engine {

static const std::vector<std::string> kFilterKeys =
    {"style", "status", "min_hp", "max_hp", "min_atk", "sort", "order", "top"};
static const std::vector<std::string> kSortKeys =
    {"id", "hp", "atk", "def", "spd", "wins", "score"};
static const std::vector<std::string> kBoardMetrics = {"score", "wins", "hp"};
static const std::vector<std::string> kStyles = {"blade", "shuriken", "chain"};
static const std::vector<std::string> kStatuses = {"ready", "dueling", "defeated"};

i64 metric_value(const Ninja &ninja, const std::string &metric) {
  if (metric == "score") return score_of(ninja);
  if (metric == "wins") return ninja.wins;
  if (metric == "hp") return ninja.hp;
  if (metric == "atk") return ninja.atk;
  if (metric == "def") return ninja.dfn;
  if (metric == "spd") return ninja.spd;
  return 0;
}

FilterSpec parse_filter_spec(const std::map<std::string, std::string> &pairs) {
  require_pairs(pairs, kFilterKeys, {});
  FilterSpec spec;
  if (pairs.count("style") != 0) {
    spec.has_style = true;
    spec.style = decode_choice(pairs.at("style"), kStyles);
  }
  if (pairs.count("status") != 0) {
    spec.has_status = true;
    spec.status = decode_choice(pairs.at("status"), kStatuses);
  }
  if (pairs.count("min_hp") != 0) spec.min_hp = decode_int(pairs.at("min_hp"), 0, 9999);
  if (pairs.count("max_hp") != 0) spec.max_hp = decode_int(pairs.at("max_hp"), 0, 9999);
  if (pairs.count("min_atk") != 0) spec.min_atk = decode_int(pairs.at("min_atk"), 0, 999);
  if (pairs.count("sort") != 0) spec.sort = decode_choice(pairs.at("sort"), kSortKeys);
  if (pairs.count("order") != 0) spec.order = decode_choice(pairs.at("order"), {"asc", "desc"});
  if (pairs.count("top") != 0) spec.top = decode_int(pairs.at("top"), 0, 64);
  if (spec.min_hp > spec.max_hp) {
    throw LexError("ARG");
  }
  return spec;
}

static bool matches(const Ninja &ninja, const FilterSpec &spec) {
  if (spec.has_style && ninja.style != spec.style) return false;
  if (spec.has_status && ninja.status != spec.status) return false;
  if (ninja.hp < spec.min_hp || ninja.hp > spec.max_hp) return false;
  return ninja.atk >= spec.min_atk;
}

std::vector<std::string> run_filter(const Registry &registry,
                                    const std::map<std::string, std::string> &pairs) {
  FilterSpec spec = parse_filter_spec(pairs);
  std::vector<const Ninja *> matched;
  for (const Ninja *ninja : reg_all(registry)) {
    if (matches(*ninja, spec)) {
      matched.push_back(ninja);
    }
  }
  std::sort(matched.begin(), matched.end(), [&spec](const Ninja *left, const Ninja *right) {
    if (spec.sort == "id") {
      if (left->id == right->id) return false;
      return spec.order == "desc" ? left->id > right->id : left->id < right->id;
    }
    i64 left_value = metric_value(*left, spec.sort);
    i64 right_value = metric_value(*right, spec.sort);
    if (left_value != right_value) {
      return spec.order == "desc" ? left_value > right_value : left_value < right_value;
    }
    return left->id < right->id;
  });
  std::size_t shown = spec.top == 0 ? matched.size()
                                    : std::min<std::size_t>(matched.size(),
                                                            static_cast<std::size_t>(spec.top));
  std::vector<std::string> lines;
  lines.push_back("FILTER count=" + std::to_string(matched.size()) +
                  " shown=" + std::to_string(shown));
  for (std::size_t index = 0; index < shown; ++index) {
    const Ninja *ninja = matched[index];
    lines.push_back("MATCH id=" + ninja->id + " hp=" + std::to_string(ninja->hp) +
                    " atk=" + std::to_string(ninja->atk) + " def=" + std::to_string(ninja->dfn) +
                    " spd=" + std::to_string(ninja->spd) + " style=" + ninja->style +
                    " status=" + ninja->status + " wins=" + std::to_string(ninja->wins) +
                    " score=" + std::to_string(score_of(*ninja)));
  }
  return lines;
}

std::vector<std::string> run_board(const Registry &registry,
                                   const std::map<std::string, std::string> &pairs) {
  require_pairs(pairs, {"metric", "top"}, {});
  std::string metric = pairs.count("metric") != 0 ? decode_choice(pairs.at("metric"), kBoardMetrics)
                                                  : "score";
  i64 top = pairs.count("top") != 0 ? decode_int(pairs.at("top"), 1, 64) : 3;
  std::vector<const Ninja *> ranked = reg_all(registry);
  std::sort(ranked.begin(), ranked.end(), [&metric](const Ninja *left, const Ninja *right) {
    i64 left_value = metric_value(*left, metric);
    i64 right_value = metric_value(*right, metric);
    if (left_value != right_value) return left_value > right_value;
    return left->id < right->id;
  });
  std::size_t shown = std::min<std::size_t>(ranked.size(), static_cast<std::size_t>(top));
  std::vector<std::string> lines;
  lines.push_back("BOARD metric=" + metric + " count=" + std::to_string(shown));
  for (std::size_t index = 0; index < shown; ++index) {
    const Ninja *ninja = ranked[index];
    lines.push_back("RANK pos=" + std::to_string(index + 1) + " id=" + ninja->id +
                    " value=" + std::to_string(metric_value(*ninja, metric)));
  }
  return lines;
}

}  // namespace engine
