#include "common.h"

bool srch_in_range(int64_t value, const int64_t *low, const int64_t *high) {
    if (low != NULL && value < *low) {
        return false;
    }
    if (high != NULL && value > *high) {
        return false;
    }
    return true;
}

int srch_filter(const Registry *reg, const char *klass, const char *role,
                const int64_t *min_atk, const int64_t *max_atk,
                Member *out, int max_out) {
    int count = 0;
    for (int index = 0; index < reg_size(reg); index++) {
        const Member *member = reg_at(reg, index);
        if (klass != NULL && strcmp(member->klass, klass) != 0) {
            continue;
        }
        if (role != NULL && strcmp(member->role, role) != 0) {
            continue;
        }
        if (!srch_in_range(member->atk, min_atk, max_atk)) {
            continue;
        }
        if (count >= max_out) {
            break;
        }
        out[count] = *member;
        count++;
    }
    return count;
}

int64_t srch_party_score(const Member *members, int count) {
    if (count == 0) {
        return 0;
    }
    int64_t off = 0;
    int64_t def = 0;
    int64_t sup = 0;
    const char *classes[MAX_MEMBERS];
    const char *roles[MAX_PARTY];
    int nclasses = 0;
    int nroles = 0;
    for (int index = 0; index < count; index++) {
        off += members[index].atk;
        def += members[index].def;
        sup += members[index].sup;
        bool seen = false;
        for (int slot = 0; slot < nclasses; slot++) {
            if (strcmp(classes[slot], members[index].klass) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            classes[nclasses] = members[index].klass;
            nclasses++;
        }
        seen = false;
        for (int slot = 0; slot < nroles; slot++) {
            if (strcmp(roles[slot], members[index].role) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            roles[nroles] = members[index].role;
            nroles++;
        }
    }
    int64_t total = off + def + sup;
    int64_t highest = off;
    if (def > highest) {
        highest = def;
    }
    if (sup > highest) {
        highest = sup;
    }
    int64_t lowest = off;
    if (def < lowest) {
        lowest = def;
    }
    if (sup < lowest) {
        lowest = sup;
    }
    int64_t balance = highest > 0 ? (lowest * 1000) / highest : 0;
    int64_t synergy = (int64_t)nclasses * 12;
    int64_t coverage = nroles == 3 ? 40 : 0;
    return (total / (int64_t)count) + (balance / 10) + synergy + coverage;
}

typedef struct {
    const Member *members;
    int count;
    int size;
    int chosen[MAX_PARTY];
    int best[MAX_PARTY];
    int best_count;
    int64_t best_score;
} PartyContext;

static void srch_visit(PartyContext *ctx, int start, int depth) {
    if (depth == ctx->size) {
        Member subset[MAX_PARTY];
        for (int index = 0; index < depth; index++) {
            subset[index] = ctx->members[ctx->chosen[index]];
        }
        int64_t score = srch_party_score(subset, depth);
        if (score > ctx->best_score) {
            ctx->best_score = score;
            ctx->best_count = depth;
            for (int index = 0; index < depth; index++) {
                ctx->best[index] = ctx->chosen[index];
            }
        }
        return;
    }
    int need = ctx->size - depth;
    int limit = ctx->count - need + 1;
    for (int index = start; index < limit; index++) {
        ctx->chosen[depth] = index;
        srch_visit(ctx, index + 1, depth + 1);
    }
}

StatusCode srch_best_party(const Member *members, int count, int size,
                           char ids[][MAX_ID_LEN + 1], int *id_count, int64_t *score) {
    *id_count = 0;
    *score = 0;
    if (size < 1 || size > MAX_PARTY || count < size) {
        return ST_PARTY_SIZE;
    }
    PartyContext ctx;
    memset(&ctx, 0, sizeof(ctx));
    ctx.members = members;
    ctx.count = count;
    ctx.size = size;
    ctx.best_score = -1;
    srch_visit(&ctx, 0, 0);
    for (int index = 0; index < ctx.best_count; index++) {
        snprintf(ids[index], MAX_ID_LEN + 1, "%s", members[ctx.best[index]].ident);
    }
    *id_count = ctx.best_count;
    *score = ctx.best_score;
    return ST_OK;
}
