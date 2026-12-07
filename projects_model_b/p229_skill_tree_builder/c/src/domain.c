#include "common.h"

int64_t dom_score(const Node *node) {
    return (int64_t)node->ranks * node->tier * 100 + node->cost * 10 + node->max_rank;
}

const char *dom_status(const Node *node, const Node *prereq) {
    if (node->ranks >= node->max_rank) {
        return "maxed";
    }
    if (node->ranks > 0) {
        return "learned";
    }
    if (node->prereq[0] != '\0' &&
        (prereq == NULL || prereq->ranks < prereq->max_rank)) {
        return "locked";
    }
    return "available";
}

int64_t dom_need_ranks(const Node *node, const Node *prereq) {
    if (node->prereq[0] == '\0' || prereq == NULL) {
        return 0;
    }
    int64_t missing = (int64_t)prereq->max_rank - prereq->ranks;
    return missing > 0 ? missing : 0;
}

bool dom_prereq_ready(const Node *node, const Node *prereq) {
    if (node->prereq[0] == '\0') {
        return true;
    }
    return prereq != NULL && prereq->ranks >= prereq->max_rank;
}
