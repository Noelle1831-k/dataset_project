#include "common.hpp"

using namespace std;

namespace engine {

i64 dom_score(const Node &node) {
    return static_cast<i64>(node.ranks) * node.tier * 100 + node.cost * 10 +
           node.max_rank;
}

string dom_status(const Node &node, const Node *prereq) {
    if (node.ranks >= node.max_rank) {
        return "maxed";
    }
    if (node.ranks > 0) {
        return "learned";
    }
    if (!node.prereq.empty() &&
        (prereq == nullptr || prereq->ranks < prereq->max_rank)) {
        return "locked";
    }
    return "available";
}

i64 dom_need_ranks(const Node &node, const Node *prereq) {
    if (node.prereq.empty() || prereq == nullptr) {
        return 0;
    }
    i64 missing = static_cast<i64>(prereq->max_rank) - prereq->ranks;
    return missing > 0 ? missing : 0;
}

bool dom_prereq_ready(const Node &node, const Node *prereq) {
    if (node.prereq.empty()) {
        return true;
    }
    return prereq != nullptr && prereq->ranks >= prereq->max_rank;
}

}  // namespace engine
