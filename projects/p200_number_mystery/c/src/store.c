#include "app.h"

static long long abs_ll(long long value) {
    if (value < 0) {
        return -value;
    }
    return value;
}

static int compare_level_ids(const void *left, const void *right) {
    const Level *la = *(const Level **)left;
    const Level *lb = *(const Level **)right;
    return strcmp(la->id, lb->id);
}

void build_sequence(Level *level) {
    int i;
    if (strcmp(level->gen, "LIN") == 0) {
        long long cur = level->a % MOD_SEQ;
        for (i = 0; i < level->n; i += 1) {
            level->seq[i] = cur;
            cur = (cur + level->b) % MOD_SEQ;
        }
        return;
    }
    if (strcmp(level->gen, "ALT") == 0) {
        for (i = 0; i < level->n; i += 1) {
            int half = i / 2;
            long long val;
            if (i % 2 == 0) {
                val = (long long)level->a + (long long)half * level->b;
            } else {
                val = (long long)level->a - (long long)(half + 1) * level->b;
            }
            level->seq[i] = abs_ll(val) % MOD_SEQ;
        }
        return;
    }
    if (strcmp(level->gen, "GEO") == 0) {
        long long cur = level->a % MOD_SEQ;
        long long mult = level->b % 97 + 1;
        for (i = 0; i < level->n; i += 1) {
            level->seq[i] = cur;
            cur = (cur * mult) % MOD_SEQ;
        }
        return;
    }
    {
        long long first = level->a % MOD_SEQ;
        long long second = (level->a + level->b) % MOD_SEQ;
        level->seq[0] = first;
        if (level->n == 1) {
            return;
        }
        level->seq[1] = second;
        for (i = 2; i < level->n; i += 1) {
            level->seq[i] = (level->seq[i - 1] + level->seq[i - 2]) % MOD_SEQ;
        }
    }
}

void compute_answer(Level *level) {
    int i;
    if (strcmp(level->op, "SUM") == 0) {
        long long total = 0;
        for (i = 0; i < level->n; i += 1) {
            total += level->seq[i];
        }
        level->answer = total;
        return;
    }
    if (strcmp(level->op, "PRODX") == 0) {
        long long prod = 1;
        for (i = 0; i < level->n; i += 1) {
            prod = (prod * (level->seq[i] % MOD_PROD)) % MOD_PROD;
        }
        level->answer = prod;
        return;
    }
    if (strcmp(level->op, "MAXGAP") == 0) {
        long long best = 0;
        for (i = 1; i < level->n; i += 1) {
            long long gap = abs_ll(level->seq[i] - level->seq[i - 1]);
            if (gap > best) {
                best = gap;
            }
        }
        level->answer = best;
        return;
    }
    {
        long long count = 0;
        for (i = 0; i < level->n; i += 1) {
            if (level->seq[i] % 2 == 0) {
                count += 1;
            }
        }
        level->answer = count;
    }
}

void store_init(Store *st) {
    memset(st, 0, sizeof(Store));
}

int store_count(const Store *st) {
    return st->count;
}

int store_find(const Store *st, const char *id) {
    int i;
    for (i = 0; i < st->count; i += 1) {
        if (strcmp(st->levels[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Level *store_get(Store *st, const char *id) {
    int index = store_find(st, id);
    if (index < 0) {
        return NULL;
    }
    return &st->levels[index];
}

Level *store_add(Store *st, const char *id) {
    Level *level;
    if (st->count >= MAX_LEVELS) {
        return NULL;
    }
    level = &st->levels[st->count];
    memset(level, 0, sizeof(Level));
    strncpy(level->id, id, MAX_ID_LEN);
    level->id[MAX_ID_LEN] = '\0';
    st->count += 1;
    return level;
}

void store_remove(Store *st, const char *id) {
    int index = store_find(st, id);
    int i;
    if (index < 0) {
        return;
    }
    for (i = index; i + 1 < st->count; i += 1) {
        st->levels[i] = st->levels[i + 1];
    }
    st->count -= 1;
}

int store_ordered(Store *st, Level **out, int cap) {
    int i;
    int total = st->count < cap ? st->count : cap;
    for (i = 0; i < total; i += 1) {
        out[i] = &st->levels[i];
    }
    qsort(out, (size_t)total, sizeof(Level *), compare_level_ids);
    return total;
}

int store_solved(Store *st, Level **out, int cap) {
    int i;
    int total = 0;
    for (i = 0; i < st->count; i += 1) {
        if (st->levels[i].solved && total < cap) {
            out[total] = &st->levels[i];
            total += 1;
        }
    }
    return total;
}

long long store_score_sum(const Store *st) {
    long long total = 0;
    int i;
    for (i = 0; i < st->count; i += 1) {
        total += st->levels[i].score;
    }
    return total;
}

int store_hint_sum(const Store *st) {
    int total = 0;
    int i;
    for (i = 0; i < st->count; i += 1) {
        total += st->levels[i].hints;
    }
    return total;
}

int store_attempt_sum(const Store *st) {
    int total = 0;
    int i;
    for (i = 0; i < st->count; i += 1) {
        total += st->levels[i].attempts;
    }
    return total;
}
