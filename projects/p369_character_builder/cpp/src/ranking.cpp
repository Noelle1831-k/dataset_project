#include "app.hpp"

bool rank_less(const Character &a, const Character &b) {
    long long sa = char_score(a);
    long long sb = char_score(b);
    if (sa != sb) {
        return sa > sb;
    }
    if (a.level != b.level) {
        return a.level > b.level;
    }
    return a.cid < b.cid;
}

void cmd_top(Store &store, const std::vector<std::string> &args,
             std::vector<std::string> &out) {
    if (args.size() != 1 || !is_int_tok(args[0])) {
        out.push_back("ERR ARGS");
        return;
    }
    long long k = to_int_tok(args[0]);
    if (!in_range_ll(k, 1, 100)) {
        out.push_back("ERR RANGE");
        return;
    }
    std::vector<Character> pool = store.items;
    std::sort(pool.begin(), pool.end(), rank_less);
    int limit = (int)k;
    if (limit > (int)pool.size()) {
        limit = (int)pool.size();
    }
    out.push_back("TOP " + std::to_string(limit));
    for (int i = 0; i < limit; i += 1) {
        const Character &ch = pool[i];
        out.push_back("TRANK " + std::to_string(i + 1) + " " + ch.cid + " "
                      + std::to_string(char_score(ch)));
    }
}
