#include "common.hpp"

using namespace std;

namespace engine {

Node Node::clone() const {
    return Node{ident, kind, complexity, deps};
}

string parseKind(const string &token) {
    if (token != KIND_MODULE && token != KIND_CLASS) {
        fail("KIND", token);
    }
    return token;
}

Node buildNode(const string &ident, const string &kind, int complexity,
               const vector<string> &deps) {
    if (find(deps.begin(), deps.end(), ident) != deps.end()) {
        fail("SELF_DEP", ident);
    }
    set<string> unique;
    for (const string &dep : deps) {
        if (!unique.insert(dep).second) {
            fail("DUP_DEP", ident);
        }
    }
    return Node{ident, kind, complexity, deps};
}

i64 edgeTotal(const vector<Node> &nodes) {
    i64 total = 0;
    for (const Node &node : nodes) {
        total += static_cast<i64>(node.deps.size());
    }
    return total;
}

string nodeLine(const Node &node, size_t impact) {
    ostringstream out;
    out << "NODE id=" << node.ident << " kind=" << node.kind
        << " complexity=" << node.complexity << " deps=" << node.deps.size()
        << " impact=" << impact;
    return out.str();
}
}  // namespace engine
