#include "common.hpp"

using namespace std;

namespace engine {
static const string IMPACT_USAGE = "IMPACT id [depth=...]";

vector<string> scanImpact(const Registry &registry,
                          const vector<string> &tokens) {
    if (tokens.size() != 1 && tokens.size() != 2) {
        fail("ARGS", IMPACT_USAGE);
    }
    string ident = parseIdent(tokens[0]);
    registry.get(ident);
    int depth = 3;
    if (tokens.size() == 2) {
        map<string, string> options = parseOptions({tokens[1]}, {"depth"});
        depth = static_cast<int>(
            parseUnsigned(options["depth"], 0, 10, "depth"));
    }
    set<string> visited;
    visited.insert(ident);
    vector<string> frontier = registry.directDependents(ident);
    vector<pair<int, string>> hits;
    for (const string &dep : frontier) {
        visited.insert(dep);
        hits.push_back({1, dep});
    }
    int distance = 1;
    while (!frontier.empty() && distance < depth) {
        vector<string> following;
        for (const string &current : frontier) {
            for (const string &dep : registry.directDependents(current)) {
                if (visited.insert(dep).second) {
                    hits.push_back({distance + 1, dep});
                    following.push_back(dep);
                }
            }
        }
        frontier = following;
        ++distance;
    }
    sort(hits.begin(), hits.end());
    size_t selected = 0;
    for (const auto &hit : hits) {
        if (hit.first <= depth) {
            ++selected;
        }
    }
    vector<string> lines{"OK IMPACT id=" + ident + " depth=" +
                         to_string(depth) + " count=" + to_string(selected)};
    for (const auto &hit : hits) {
        if (hit.first > depth) {
            continue;
        }
        const Node &node = registry.get(hit.second);
        lines.push_back("HIT " + to_string(hit.first) + " id=" + node.ident +
                        " complexity=" + to_string(node.complexity));
    }
    return lines;
}

static bool compareNodes(const Node &left, const Node &right, const string &order,
                         const Registry &registry) {
    if (order == "complexity" && left.complexity != right.complexity) {
        return left.complexity > right.complexity;
    }
    if (order == "deps" && left.deps.size() != right.deps.size()) {
        return left.deps.size() > right.deps.size();
    }
    if (order == "fanout") {
        size_t leftCount = registry.directDependents(left.ident).size();
        size_t rightCount = registry.directDependents(right.ident).size();
        if (leftCount != rightCount) {
            return leftCount > rightCount;
        }
    }
    return left.ident < right.ident;
}

vector<string> filterNodes(const Registry &registry,
                           const vector<string> &tokens) {
    map<string, string> options = parseOptions(
        tokens, {"kind", "min", "max", "sort", "limit"});
    bool hasKind = hasOption(options, "kind");
    string kind = hasKind ? parseKind(options["kind"]) : "";
    i64 low = hasOption(options, "min")
                  ? parseUnsigned(options["min"], MIN_COMPLEXITY,
                                  MAX_COMPLEXITY, "min") : MIN_COMPLEXITY;
    i64 high = hasOption(options, "max")
                   ? parseUnsigned(options["max"], MIN_COMPLEXITY,
                                   MAX_COMPLEXITY, "max") : MAX_COMPLEXITY;
    if (low > high) {
        fail("RANGE", "min>max");
    }
    string order = hasOption(options, "sort") ? options["sort"] : "id";
    if (order != "id" && order != "complexity" && order != "deps" &&
        order != "fanout") {
        fail("ARGS", "sort=" + order);
    }
    bool hasLimit = hasOption(options, "limit");
    size_t limit = hasLimit
                       ? static_cast<size_t>(parseUnsigned(
                             options["limit"], 0, 1000, "limit")) : 0;
    vector<Node> matched;
    for (const Node &node : registry.allNodes()) {
        if (hasKind && node.kind != kind) {
            continue;
        }
        if (node.complexity >= low && node.complexity <= high) {
            matched.push_back(node);
        }
    }
    sort(matched.begin(), matched.end(), [&](const Node &left, const Node &right) {
        return compareNodes(left, right, order, registry);
    });
    vector<int> values;
    for (const Node &node : matched) {
        values.push_back(node.complexity);
    }
    size_t shown = hasLimit ? min(limit, matched.size()) : matched.size();
    vector<string> lines{summaryLine(matched.size(), shown, values)};
    for (size_t index = 0; index < shown; ++index) {
        const Node &node = matched[index];
        lines.push_back(nodeLine(
            node, registry.directDependents(node.ident).size()));
    }
    return lines;
}
}  // namespace engine
