#ifndef CODE_VIEWER_COMMON_HPP
#define CODE_VIEWER_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

inline const std::string KIND_MODULE = "module";
inline const std::string KIND_CLASS = "class";
inline const int MIN_COMPLEXITY = 0;
inline const int MAX_COMPLEXITY = 1000;

struct CliError {
    std::string code;
    std::string detail;
    CliError(const std::string &code_value, const std::string &detail_value)
        : code(code_value), detail(detail_value) {}
};

[[noreturn]] void fail(const std::string &code, const std::string &detail = "");
std::vector<std::string> tokenize(const std::string &line);
std::string parseIdent(const std::string &token);
i64 parseUnsigned(const std::string &token, i64 low, i64 high,
                  const std::string &name);
std::vector<std::string> parseDeps(const std::string &token);
std::map<std::string, std::string> parseOptions(
    const std::vector<std::string> &tokens,
    const std::vector<std::string> &allowed);
bool hasOption(const std::map<std::string, std::string> &options,
               const std::string &key);

struct Node {
    std::string ident;
    std::string kind;
    int complexity;
    std::vector<std::string> deps;
    Node clone() const;
};

std::string parseKind(const std::string &token);
Node buildNode(const std::string &ident, const std::string &kind,
               int complexity, const std::vector<std::string> &deps);
i64 edgeTotal(const std::vector<Node> &nodes);
std::string nodeLine(const Node &node, std::size_t impact);

class Registry {
public:
    bool exists(const std::string &ident) const;
    const Node &get(const std::string &ident) const;
    void add(const Node &node);
    void replace(const Node &node);
    void remove(const std::string &ident);
    std::vector<std::string> directDependents(const std::string &ident) const;
    std::vector<Node> allNodes() const;
    std::size_t count() const;
    i64 edges() const;
    std::map<std::string, Node> snapshot() const;
    void restore(const std::map<std::string, Node> &snapshot);
private:
    std::map<std::string, Node> nodes_;
    std::map<std::string, std::vector<std::string>> reverse_;
    void rebuildIndex();
};

class JournalLog {
public:
    void record(const Registry &registry);
    std::size_t size() const;
    std::size_t rollback(Registry &registry, int steps);
private:
    std::vector<std::map<std::string, Node>> history_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> registerCommand(const std::vector<std::string> &tokens);
    std::vector<std::string> updateCommand(const std::vector<std::string> &tokens);
    std::vector<std::string> removeCommand(const std::vector<std::string> &tokens);
    std::vector<std::string> rollbackCommand(const std::vector<std::string> &tokens);
private:
    Registry &registry_;
    JournalLog &journal_;
    std::string stateLine(const std::string &verb, const Node &node) const;
    void checkDeps(const std::string &ident,
                   const std::vector<std::string> &deps) const;
};

std::vector<std::string> scanImpact(const Registry &registry,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> filterNodes(const Registry &registry,
                                     const std::vector<std::string> &tokens);

i64 meanX100(const std::vector<int> &values);
i64 medianX100(const std::vector<int> &values);
std::string formatX100(i64 value);
std::string summaryLine(std::size_t total, std::size_t shown,
                        const std::vector<int> &values);
}  // namespace engine

#endif
