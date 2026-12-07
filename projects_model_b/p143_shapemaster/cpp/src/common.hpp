#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using ArgMap = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

class ProtocolError : public std::exception {
 public:
  std::string code;
  explicit ProtocolError(std::string value);
  const char* what() const noexcept override;
};

struct Shape {
  std::string id;
  std::string kind;
  i64 x = 0;
  i64 y = 0;
  i64 w = 1;
  i64 h = 1;
  int layer = 0;
  std::string tint;
  i64 area() const;
  Shape clone() const;
};

struct Registry {
  std::unordered_map<std::string, Shape> items;
  i64 total_defined = 0;
  i64 total_removed = 0;
  size_t count() const;
  const Shape* find(const std::string& ident) const;
  void add(const Shape& shape);
  void replace(const Shape& shape);
  void remove(const std::string& ident);
  std::vector<Shape> shapes() const;
  std::vector<Shape> snapshot() const;
  void restore(const std::vector<Shape>& snapshot);
  int layer_max() const;
};

struct Journal {
  std::vector<std::vector<Shape>> snapshots;
  std::vector<std::string> labels;
  Journal();
  i64 revision() const;
  i64 record(const Registry& registry, const std::string& label);
  i64 rollback(Registry& registry, i64 steps);
  std::string last_label() const;
};

struct Engine {
  Registry registry;
  Journal journal;
  std::string define(const ArgMap& pairs);
  std::string update(const ArgMap& pairs);
  std::string remove(const ArgMap& pairs);
  std::string rollback(const ArgMap& pairs);
};

namespace lex {
struct Tokens {
  std::string command;
  std::vector<std::string> parts;
};
Tokens split_line(const std::string& line);
ArgMap decode_pairs(const std::vector<std::string>& parts);
void ensure_keys(const ArgMap& pairs, const std::vector<std::string>& allowed);
i64 read_int(const ArgMap& pairs, const std::string& name,
             std::optional<i64> fallback = std::nullopt,
             std::optional<i64> low = std::nullopt,
             std::optional<i64> high = std::nullopt);
std::string read_enum(const ArgMap& pairs, const std::string& name,
                      const std::vector<std::string>& choices,
                      std::optional<std::string> fallback = std::nullopt);
std::string read_id(const ArgMap& pairs, const std::string& name = "id");
}  // namespace lex

namespace dom {
extern const std::vector<std::string> KINDS;
extern const std::vector<std::string> TINTS;
Shape build_shape(const ArgMap& pairs);
Shape merge_shape(const Shape& shape, const ArgMap& pairs);
}  // namespace dom

namespace srch {
std::string render_filter(const std::vector<Shape>& shapes, const ArgMap& pairs);
}  // namespace srch

namespace met {
std::string render_report(const std::vector<Shape>& shapes);
}  // namespace met

namespace cmd {
std::string dispatch(const std::string& command, const ArgMap& pairs, Engine& engine);
int run_stream(std::istream& stream);
}  // namespace cmd
}  // namespace engine
