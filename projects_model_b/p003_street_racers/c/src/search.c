#include "common.h"

static bool srch_before(const Racer *left, const Racer *right, int order) {
    if (order == 1) {
        if (left->best != right->best) return left->best > right->best;
        if (left->total != right->total) return left->total > right->total;
        if (left->runs != right->runs) return left->runs > right->runs;
        return strcmp(left->id, right->id) < 0;
    }
    if (order == 2) {
        if (left->runs != right->runs) return left->runs > right->runs;
        if (left->total != right->total) return left->total > right->total;
        if (left->best != right->best) return left->best > right->best;
        return strcmp(left->id, right->id) < 0;
    }
    if (order == 3) {
        int cmp = strcmp(left->id, right->id);
        if (cmp != 0) return cmp < 0;
        return left->total > right->total;
    }
    if (left->total != right->total) return left->total > right->total;
    if (left->best != right->best) return left->best > right->best;
    if (left->runs != right->runs) return left->runs > right->runs;
    return strcmp(left->id, right->id) < 0;
}

void srch_standings(const Registry *registry, const LexedLine *line,
                    char *out, size_t cap) {
    static const char *allowed[] = {"class", "sort", "limit", "min"};
    static const char *classes[] = {"all", "stock", "muscle", "tuner"};
    static const char *orders[] = {"total", "best", "runs", "id"};
    if (lex_extra(line, allowed, 4)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    const char *klass = "all";
    const char *order = "total";
    int limit = 5;
    int minimum = 0;
    if (lex_arg(line, "class") != NULL) {
        int index = lex_choice(lex_arg(line, "class"), classes, 4);
        if (index < 0) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        klass = classes[index];
    }
    if (lex_arg(line, "sort") != NULL) {
        int index = lex_choice(lex_arg(line, "sort"), orders, 4);
        if (index < 0) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        order = orders[index];
    }
    if (lex_arg(line, "limit") != NULL
        && !lex_parse_int(lex_arg(line, "limit"), 1, 20, &limit)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (lex_arg(line, "min") != NULL
        && !lex_parse_int(lex_arg(line, "min"), 0, 10000, &minimum)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    const Racer *pool[SR_MAX_RACERS];
    int pool_count = 0;
    for (int i = 0; i < registry->count; ++i) {
        const Racer *racer = &registry->racers[i];
        if (strcmp(klass, "all") != 0 && strcmp(racer->klass, klass) != 0) {
            continue;
        }
        if (racer->total < minimum) {
            continue;
        }
        pool[pool_count] = racer;
        pool_count += 1;
    }
    if (pool_count == 0) {
        snprintf(out, cap, "ERR EMPTY");
        return;
    }
    int order_index = order == orders[0] ? 0 : order == orders[1] ? 1
        : order == orders[2] ? 2 : 3;
    for (int i = 1; i < pool_count; ++i) {
        const Racer *key = pool[i];
        int j = i - 1;
        while (j >= 0 && srch_before(key, pool[j], order_index)) {
            pool[j + 1] = pool[j];
            j -= 1;
        }
        pool[j + 1] = key;
    }
    int shown = pool_count < limit ? pool_count : limit;
    int written = snprintf(out, cap, "OK STANDINGS count=%d", shown);
    size_t used = written > 0 ? (size_t)written : 0;
    for (int i = 0; i < shown && used < cap; ++i) {
        const Racer *racer = pool[i];
        written = snprintf(out + used, cap - used,
                           "\nRANK pos=%d id=%s class=%s total=%d best=%d runs=%d",
                           i + 1, racer->id, racer->klass, racer->total,
                           racer->best, racer->runs);
        if (written > 0) {
            used += (size_t)written;
        }
    }
}
