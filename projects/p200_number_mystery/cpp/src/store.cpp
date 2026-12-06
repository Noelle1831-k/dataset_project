#include "app.hpp"

using namespace std;

static long long abs_ll(long long value) {
    if (value < 0) {
        return -value;
    }
    return value;
}

Level::Level()
    : a(0), b(0), n(0), answer(0), solved(false), attempts(0), hints(0), score(0) {
}

vector<long long> build_sequence(const string &gen, int a, int b, int n) {
    vector<long long> seq;
    if (gen == "LIN") {
        long long cur = a % MOD_SEQ;
        for (int i = 0; i < n; i += 1) {
            seq.push_back(cur);
            cur = (cur + b) % MOD_SEQ;
        }
        return seq;
    }
    if (gen == "ALT") {
        for (int i = 0; i < n; i += 1) {
            int half = i / 2;
            long long val;
            if (i % 2 == 0) {
                val = (long long)a + (long long)half * b;
            } else {
                val = (long long)a - (long long)(half + 1) * b;
            }
            seq.push_back(abs_ll(val) % MOD_SEQ);
        }
        return seq;
    }
    if (gen == "GEO") {
        long long cur = a % MOD_SEQ;
        long long mult = b % 97 + 1;
        for (int i = 0; i < n; i += 1) {
            seq.push_back(cur);
            cur = (cur * mult) % MOD_SEQ;
        }
        return seq;
    }
    long long first = a % MOD_SEQ;
    long long second = (a + b) % MOD_SEQ;
    if (n == 1) {
        seq.push_back(first);
        return seq;
    }
    seq.push_back(first);
    seq.push_back(second);
    int index = 2;
    while (index < n) {
        long long next = (seq[index - 1] + seq[index - 2]) % MOD_SEQ;
        seq.push_back(next);
        index += 1;
    }
    return seq;
}

long long compute_answer(const string &op, const vector<long long> &seq) {
    if (op == "SUM") {
        long long total = 0;
        for (size_t i = 0; i < seq.size(); i += 1) {
            total += seq[i];
        }
        return total;
    }
    if (op == "PRODX") {
        long long prod = 1;
        for (size_t i = 0; i < seq.size(); i += 1) {
            prod = (prod * (seq[i] % MOD_PROD)) % MOD_PROD;
        }
        return prod;
    }
    if (op == "MAXGAP") {
        long long best = 0;
        for (size_t i = 1; i < seq.size(); i += 1) {
            long long gap = abs_ll(seq[i] - seq[i - 1]);
            if (gap > best) {
                best = gap;
            }
        }
        return best;
    }
    long long count = 0;
    for (size_t i = 0; i < seq.size(); i += 1) {
        if (seq[i] % 2 == 0) {
            count += 1;
        }
    }
    return count;
}

Level make_level(const string &id, const string &gen, const string &op,
                 int a, int b, int n) {
    Level level;
    level.id = id;
    level.gen = gen;
    level.op = op;
    level.a = a;
    level.b = b;
    level.n = n;
    level.seq = build_sequence(gen, a, b, n);
    level.answer = compute_answer(op, level.seq);
    return level;
}

Snapshot snapshot_of(const Level &level) {
    Snapshot snap;
    snap.solved = level.solved;
    snap.attempts = level.attempts;
    snap.hints = level.hints;
    snap.score = level.score;
    return snap;
}

void restore_level(Level &level, const Snapshot &snap) {
    level.solved = snap.solved;
    level.attempts = snap.attempts;
    level.hints = snap.hints;
    level.score = snap.score;
}

int store_count(const Store &store) {
    return (int)store.levels.size();
}

bool store_has(const Store &store, const string &id) {
    return store.levels.find(id) != store.levels.end();
}

Level *store_get(Store &store, const string &id) {
    map<string, Level>::iterator it = store.levels.find(id);
    if (it == store.levels.end()) {
        return NULL;
    }
    return &it->second;
}

void store_add(Store &store, const Level &level) {
    store.levels[level.id] = level;
}

void store_remove(Store &store, const string &id) {
    store.levels.erase(id);
}

vector<string> store_ids(const Store &store) {
    vector<string> ids;
    for (map<string, Level>::const_iterator it = store.levels.begin();
         it != store.levels.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

vector<Level *> store_ordered(Store &store) {
    vector<Level *> list;
    for (map<string, Level>::iterator it = store.levels.begin();
         it != store.levels.end(); ++it) {
        list.push_back(&it->second);
    }
    return list;
}

vector<Level *> store_solved(Store &store) {
    vector<Level *> list;
    vector<Level *> all = store_ordered(store);
    for (size_t i = 0; i < all.size(); i += 1) {
        if (all[i]->solved) {
            list.push_back(all[i]);
        }
    }
    return list;
}

long long store_score_sum(const Store &store) {
    long long total = 0;
    for (map<string, Level>::const_iterator it = store.levels.begin();
         it != store.levels.end(); ++it) {
        total += it->second.score;
    }
    return total;
}

int store_hint_sum(const Store &store) {
    int total = 0;
    for (map<string, Level>::const_iterator it = store.levels.begin();
         it != store.levels.end(); ++it) {
        total += it->second.hints;
    }
    return total;
}

int store_attempt_sum(const Store &store) {
    int total = 0;
    for (map<string, Level>::const_iterator it = store.levels.begin();
         it != store.levels.end(); ++it) {
        total += it->second.attempts;
    }
    return total;
}
