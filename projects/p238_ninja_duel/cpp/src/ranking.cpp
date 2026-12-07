#include "app.hpp"

namespace duel {

int score_ninja(const Ninja &n) {
    int total = n.hp * 100 + n.stamina * 10 + n.atk * 5;
    total += stance_score(n.stance);
    return total;
}

static bool rank_before(const Ninja *a, const Ninja *b) {
    int sa = score_ninja(*a);
    int sb = score_ninja(*b);
    if (sa != sb) {
        return sa > sb;
    }
    return a->seq < b->seq;
}

std::string handle_top(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    int duel = 0;
    if (!parse_duel(args[0], st.duels, &duel)) {
        return "ERR NO_DUEL";
    }
    long long k = 0;
    if (!parse_int(args[1], &k)) {
        return "ERR ARGS";
    }
    if (k <= 0) {
        return "ERR ARGS";
    }
    std::vector<const Ninja *> pool = living_in_duel(st, duel);
    std::sort(pool.begin(), pool.end(), rank_before);
    size_t keep = pool.size();
    if ((size_t)k < keep) {
        keep = (size_t)k;
    }
    std::string line = "TOP d" + std::to_string(duel) + " " + std::to_string(keep);
    for (size_t i = 0; i < keep; i += 1) {
        line += " " + pool[i]->nid + ":" + std::to_string(score_ninja(*pool[i]));
    }
    return line;
}

}
