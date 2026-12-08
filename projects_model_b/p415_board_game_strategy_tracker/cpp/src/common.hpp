#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class Archetype { Rush, Control, Econ, Hybrid };
enum class Action { Claim, Build, Strike, Adapt };

struct CliError : std::runtime_error {
  std::string code;
  explicit CliError(const std::string &value) : std::runtime_error(value), code(value) {}
};

struct Strategy {
  std::string ident;
  Archetype archetype = Archetype::Rush;
  i64 risk = 0;
  i64 focus = 0;
  i64 score = 0;
  i64 moves = 0;
};

struct Snapshot {
  i64 score = 0;
  i64 risk = 0;
  i64 focus = 0;
  i64 moves = 0;
};

struct FilterSpec {
  bool hasArchetype = false;
  Archetype archetype = Archetype::Rush;
  i64 minScore = 0;
  std::string sort = "score";
  i64 limit = 5;
};

struct Tokens { std::vector<std::string> words; };

namespace lex {
Tokens tokenize(const std::string &line);
i64 parseInt(const std::string &token, i64 low, i64 high);
std::string parseIdent(const std::string &token);
Archetype parseArchetype(const std::string &token);
Action parseAction(const std::string &token);
FilterSpec parseFilter(const std::vector<std::string> &args);
}

namespace dom {
std::string archName(Archetype value);
Strategy create(const std::string &ident, Archetype archetype, i64 risk, i64 focus);
void applyMove(Strategy &strategy, Action action, i64 tile, i64 value);
Snapshot snapshot(const Strategy &strategy);
void restore(Strategy &strategy, const Snapshot &snap);
std::string grade(i64 score);
}

namespace reg {
void add(std::unordered_map<std::string, Strategy> &items, const Strategy &strategy);
Strategy *find(std::unordered_map<std::string, Strategy> &items, const std::string &ident);
const Strategy *find(const std::unordered_map<std::string, Strategy> &items, const std::string &ident);
std::vector<Strategy> values(const std::unordered_map<std::string, Strategy> &items);
i64 totalMoves(const std::unordered_map<std::string, Strategy> &items);
i64 totalScore(const std::unordered_map<std::string, Strategy> &items);
}

namespace jrn {
void reset(std::unordered_map<std::string, std::vector<Snapshot>> &stacks,
           const std::string &ident, const Snapshot &snap);
void record(std::unordered_map<std::string, std::vector<Snapshot>> &stacks,
            const std::string &ident, const Snapshot &snap);
Snapshot undo(std::unordered_map<std::string, std::vector<Snapshot>> &stacks,
              const std::string &ident, i64 count);
}

namespace ops {
using Registry = std::unordered_map<std::string, Strategy>;
using Journal = std::unordered_map<std::string, std::vector<Snapshot>>;
std::vector<std::string> init(Registry &registry, Journal &journal, const std::vector<std::string> &args);
std::vector<std::string> move(Registry &registry, Journal &journal, const std::vector<std::string> &args);
std::vector<std::string> undo(Registry &registry, Journal &journal, const std::vector<std::string> &args);
std::vector<std::string> eval(const Registry &registry, const std::vector<std::string> &args);
std::vector<std::string> filter(const Registry &registry, const std::vector<std::string> &args);
std::vector<std::string> report(const Registry &registry, const std::vector<std::string> &args);
}

namespace srch {
std::vector<Strategy> filter(const std::vector<Strategy> &items, const FilterSpec &spec);
}

namespace met {
i64 median(const std::vector<i64> &values);
std::vector<std::string> report(const std::unordered_map<std::string, Strategy> &items);
}
}
