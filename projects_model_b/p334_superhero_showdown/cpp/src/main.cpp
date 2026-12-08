#include "common.hpp"

namespace engine {

static std::vector<std::string> handleLeaderboard(Registry& registry, const Fields& fields) {
  const std::string unknown = lex_rejectUnknown(fields, {"k", "min"});
  if (!unknown.empty()) {
    return {"ERR " + unknown};
  }
  const FieldResult limit = ops_fieldInt(fields, "k", TOPK_MIN, TOPK_MAX);
  if (limit.status != Status::Ok) {
    return {"ERR " + limit.err};
  }
  i64 floor = DAMAGE_MIN;
  const auto it = fields.find("min");
  if (it != fields.end()) {
    const FieldResult decoded = lex_decodeRange(it->second, DAMAGE_MIN, DAMAGE_MAX);
    if (decoded.status != Status::Ok) {
      return {"ERR " + decoded.err};
    }
    floor = decoded.value;
  }
  const std::vector<const Hero*> heroes = srch_topHeroes(registry, limit.value, floor);
  return met_leaderboard(heroes);
}

static std::vector<std::string> handleReport(const Registry& registry, const Journal& journal,
                                             const Fields& fields) {
  const std::string unknown = lex_rejectUnknown(fields, {"vid"});
  if (!unknown.empty()) {
    return {"ERR " + unknown};
  }
  const auto it = fields.find("vid");
  if (it == fields.end()) {
    return {met_report(registry, journal)};
  }
  if (!lex_validId(it->second)) {
    return {"ERR SYNTAX"};
  }
  const Villain* villain = reg_findVillain(registry, it->second);
  if (villain == nullptr) {
    return {"ERR NO_VILLAIN"};
  }
  return {met_villain(*villain)};
}

DispatchResult dispatch(Registry& registry, Journal& journal, const std::string& rawLine) {
  DispatchResult result;
  const std::vector<std::string> tokens = lex_split(rawLine);
  if (tokens.empty()) {
    return result;
  }
  const std::string command = tokens[0];
  if (command == "EXIT" || command == "QUIT") {
    result.stop = true;
    return result;
  }
  Fields fields;
  std::string err;
  const std::vector<std::string> args(tokens.begin() + 1, tokens.end());
  if (!lex_decodeKv(args, fields, err)) {
    result.lines.push_back("ERR " + err);
    return result;
  }
  if (command == "ROSTER") {
    result.lines = ops_roster(registry, fields);
  } else if (command == "SUMMON") {
    result.lines = ops_summon(registry, fields);
  } else if (command == "STRIKE") {
    result.lines = ops_strike(registry, journal, fields);
  } else if (command == "ROLLBACK") {
    result.lines = ops_rollback(registry, journal, fields);
  } else if (command == "LEADERBOARD") {
    result.lines = handleLeaderboard(registry, fields);
  } else if (command == "REPORT") {
    result.lines = handleReport(registry, journal, fields);
  } else {
    result.lines.push_back("ERR CMD");
  }
  return result;
}

}  // namespace engine

int main() {
  using namespace engine;
  Registry registry;
  Journal journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    const DispatchResult result = dispatch(registry, journal, line);
    for (std::size_t i = 0; i < result.lines.size(); ++i) {
      std::cout << result.lines[i] << "\n";
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}
