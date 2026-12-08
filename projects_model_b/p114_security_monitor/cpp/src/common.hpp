#pragma once

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    BadValue,
    Syntax,
    Exists,
    NotFound,
    NoRev,
    UnknownCmd
};

struct Error {
    Status status;
};

struct Node {
    std::string id;
    std::string ip;
    std::string zone;
    std::string kind;
    i64 risk = 0;
    std::string state = "OPEN";
};

struct FilterQuery {
    bool has_zone = false;
    bool has_kind = false;
    bool has_state = false;
    bool has_min = false;
    bool has_max = false;
    std::string zone;
    std::string kind;
    std::string state;
    std::string sort = "id";
    std::string order = "asc";
    i64 min_risk = 0;
    i64 max_risk = 1000;
    i64 limit = 0;
};

struct Registry {
    std::map<std::string, Node> items;
    void add(const Node &node);
    Node *get(const std::string &node_id);
    const Node *get(const std::string &node_id) const;
    bool remove(const std::string &node_id);
    std::vector<Node> all() const;
    std::map<std::string, Node> snapshot() const;
    void restore(const std::map<std::string, Node> &state);
    std::size_t count() const;
};

struct Journal {
    std::vector<std::map<std::string, Node>> states;
    i64 version = 0;
    Journal();
    void commit(const std::map<std::string, Node> &state);
    std::map<std::string, Node> rollback(i64 target);
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> register_node(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> update(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> remove(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> rollback(const std::map<std::string, std::string> &pairs);

private:
    Registry &registry_;
    Journal &journal_;
    void commit();
    std::vector<std::string> alerts(const Node &node) const;
};

std::vector<std::string> tokenize(const std::string &line);
std::map<std::string, std::string> parse_pairs(const std::vector<std::string> &tokens);
i64 parse_int(const std::string &raw);
i64 bounded_int(const std::string &raw, i64 low, i64 high);
void require_keys(const std::map<std::string, std::string> &pairs,
                  const std::vector<std::string> &allowed,
                  const std::vector<std::string> &required);
std::string to_upper(std::string text);
const char *status_code(Status status);

bool valid_token(const std::string &text, std::size_t limit = 32);
Node build_node(const std::map<std::string, std::string> &pairs);
std::string parse_state(const std::string &raw);
std::string severity(i64 risk, const std::string &state);

FilterQuery parse_filter(const std::map<std::string, std::string> &pairs);
std::vector<std::string> run_filter(const Registry &registry,
                                   const std::map<std::string, std::string> &pairs);
std::string format_node(const Node &node, i64 revision = -1);
std::string build_report(const std::vector<Node> &nodes, i64 revision);

} // namespace engine
