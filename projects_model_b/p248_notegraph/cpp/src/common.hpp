#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, Syntax, BadArg, NotFound, Exists, Empty, UnknownCmd };
const char *status_text(Status status);

class CliError : public std::exception {
 public:
  explicit CliError(Status status) : status_(status) {}
  Status status() const { return status_; }
  const char *what() const noexcept override { return status_text(status_); }

 private:
  Status status_;
};

inline const std::vector<std::string> COLORS = {
    "blue", "green", "red", "amber", "violet", "gray"};
inline const std::string DEFAULT_COLOR = "blue";
constexpr int DEFAULT_NODE_WEIGHT = 50;
constexpr int DEFAULT_LINK_WEIGHT = 10;
constexpr int MIN_WEIGHT = 0;
constexpr int MAX_WEIGHT = 100;

struct Node {
  std::string id;
  std::string label;
  std::string color;
  int weight = DEFAULT_NODE_WEIGHT;
};

struct Edge {
  std::string src;
  std::string dst;
  std::string label;
  int weight = DEFAULT_LINK_WEIGHT;
};

struct Incident {
  int incoming = 0;
  int outgoing = 0;
  int in_weight = 0;
  int out_weight = 0;
};

struct Influence {
  i64 score = 0;
  int incoming = 0;
  int outgoing = 0;
};

struct Lexed {
  std::string command;
  Args args;
};

std::optional<Lexed> parse_line(const std::string &line);
void require_args(const Args &args, const std::vector<std::string> &allowed,
                  const std::vector<std::string> &required = {});
int read_int(const Args &args, const std::string &key,
             std::optional<int> fallback, int low, int high);
std::string read_enum(const Args &args, const std::string &key,
                      const std::vector<std::string> &choices,
                      std::optional<std::string> fallback);
std::string read_id(const Args &args, const std::string &key, bool required = true);
std::string read_label(const Args &args, const std::string &key, bool required = true);
bool is_identifier(const std::string &value, size_t limit = 32);
bool is_label(const std::string &value);

Node make_node(const std::string &id, const std::string &label,
               const std::string &color, int weight);
Edge make_edge(const std::string &src, const std::string &dst,
               const std::string &label, int weight);
void apply_update(Node &node, std::optional<std::string> label,
                  std::optional<std::string> color, std::optional<int> weight);

struct Registry {
  std::map<std::string, Node> nodes;
  std::map<std::pair<std::string, std::string>, Edge> edges;
  void add_node(const Node &node);
  void add_edge(const Edge &edge);
  int remove_node(const std::string &id);
  int node_count() const;
  int edge_count() const;
  Incident incident_weights(const std::string &id) const;
  Influence influence(const Node &node) const;
  Registry clone() const;
  void restore(const Registry &snapshot);
};

class JournalLog {
 public:
  void remember(const Registry &snapshot);
  int available() const;
  int rollback(Registry &registry, int steps);

 private:
  std::vector<Registry> snapshots_;
};

class OperationEngine {
 public:
  std::vector<std::string> add(const Args &args);
  std::vector<std::string> link(const Args &args);
  std::vector<std::string> update(const Args &args);
  std::vector<std::string> remove(const Args &args);
  std::vector<std::string> rollback(const Args &args);
  Registry registry;
  JournalLog journal;

 private:
  std::vector<std::string> commit(const Registry &before,
                                  const std::vector<std::string> &lines);
};

std::vector<std::string> filter_nodes(const Registry &registry, const Args &args);
std::vector<std::string> render_report(const Registry &registry, const Args &args);
std::vector<std::string> dispatch(OperationEngine &engine, const std::string &command,
                                  const Args &args, bool &stop);
std::vector<std::string> run(std::istream &input);

}  // namespace engine
