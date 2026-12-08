#include "common.hpp"

using namespace std;

namespace engine {

Node makeNode(const string& name, i64 loc) {
    Node node;
    node.name = name;
    node.loc = loc;
    return node;
}

bool makeEdge(const string& src, const string& dst) {
    if (src == dst) return false;
    if (src.empty() || dst.empty()) return false;
    return true;
}

bool isValidTransition(i64 before, i64 after) {
    if (before < 0 || after < 0) return false;
    return before <= after;
}

i64 densityBp(i64 nodes, i64 edges) {
    if (nodes <= 1) return 0;
    i64 denom = nodes * (nodes - 1);
    if (denom <= 0) return 0;
    return (edges * 10000) / denom;
}

string formatPair(const string& src, const string& dst) {
    return src + ">" + dst;
}

}  // namespace engine
