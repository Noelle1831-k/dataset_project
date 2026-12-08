#include "common.h"

typedef struct {
    int64_t fare;
    int index;
    const char *ident;
} Candidate;

static int ops_candidate_cmp(const void *left, const void *right) {
    const Candidate *a = (const Candidate *)left;
    const Candidate *b = (const Candidate *)right;
    if (a->fare != b->fare) {
        return a->fare < b->fare ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

StatusCode ops_register(Engine *engine, const Args *args) {
    Provider provider;
    StatusCode status = dom_registration(args, &provider);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(&engine->reg, provider.ident) != NULL) {
        return ST_DUPLICATE;
    }
    if (engine->reg.provider_count >= MAX_PROVIDERS) {
        return ST_INTERNAL;
    }
    jrn_provider(&engine->jrn, engine->reg.provider_count);
    reg_add_provider(&engine->reg, &provider);
    printf("OK provider=%s mode=%s\n", provider.ident, provider.mode);
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const Args *args) {
    char ident[17];
    int64_t discount = 0;
    int index;
    StatusCode status = dom_update_request(args, ident, sizeof ident, &discount);
    if (status != ST_OK) {
        return status;
    }
    index = reg_index(&engine->reg, ident);
    if (index == engine->reg.provider_count) {
        return ST_NOT_FOUND;
    }
    jrn_discount(&engine->jrn, index, engine->reg.providers[index].discount_bp);
    engine->reg.providers[index].discount_bp = discount;
    printf("OK provider=%s discount_bp=%" PRId64 "\n", ident, discount);
    return ST_OK;
}

StatusCode ops_quote(Engine *engine, const Args *args) {
    char route[25];
    int64_t distance = 0;
    int64_t duration = 0;
    Candidate ranked[MAX_PROVIDERS];
    Quote quote;
    int count;
    int i;
    StatusCode status = dom_quote_request(args, route, sizeof route, &distance, &duration);
    if (status != ST_OK) {
        return status;
    }
    if (engine->reg.provider_count == 0) {
        return ST_EMPTY;
    }
    count = engine->reg.provider_count;
    for (i = 0; i < count; ++i) {
        ranked[i].fare = dom_fare(&engine->reg.providers[i], distance, duration);
        ranked[i].index = i;
        ranked[i].ident = engine->reg.providers[i].ident;
    }
    qsort(ranked, (size_t)count, sizeof ranked[0], ops_candidate_cmp);
    if (engine->reg.quote_count + count > MAX_QUOTES) {
        return ST_INTERNAL;
    }
    jrn_quotes(&engine->jrn, engine->reg.quote_count);
    strcpy(quote.route, route);
    for (i = 0; i < count; ++i) {
        Provider *provider = &engine->reg.providers[ranked[i].index];
        strcpy(quote.provider, provider->ident);
        strcpy(quote.mode, provider->mode);
        quote.fare = ranked[i].fare;
        quote.best = i == 0;
        reg_add_quote(&engine->reg, &quote);
    }
    met_best(&engine->reg.quotes[engine->reg.quote_count - count]);
    for (i = 0; i < count; ++i) {
        met_rank(&engine->reg.quotes[engine->reg.quote_count - count + i], i + 1);
    }
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Args *args) {
    int steps = 0;
    int undone = 0;
    JEntry entry;
    StatusCode status = dom_steps_request(args, &steps);
    if (status != ST_OK) {
        return status;
    }
    if (jrn_count(&engine->jrn) == 0) {
        return ST_EMPTY;
    }
    while (undone < steps && jrn_pop(&engine->jrn, &entry)) {
        if (entry.kind == 1) {
            reg_remove_at(&engine->reg, entry.index);
        } else if (entry.kind == 2) {
            engine->reg.providers[entry.index].discount_bp = entry.old_discount;
        } else {
            engine->reg.quote_count = entry.old_count;
        }
        undone += 1;
    }
    met_rollback(undone, jrn_count(&engine->jrn));
    return ST_OK;
}
