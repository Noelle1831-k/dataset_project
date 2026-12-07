#include "app.h"

void format_kingdom(const Kingdom *realm, char *buffer, int size) {
    snprintf(buffer, (size_t)size,
             "KINGDOM %s score=%lld gold=%lld food=%lld wood=%lld "
             "stone=%lld turn=%lld terr=%lld farm=%lld mine=%lld "
             "lumber=%lld barracks=%lld wall=%lld inf=%lld arc=%lld "
             "cav=%lld agri=%lld metal=%lld logi=%lld army=%lld",
             realm->kid, score_of(realm), realm->gold, realm->food,
             realm->wood, realm->stone, realm->turn, realm->territory,
             realm->farms, realm->mines, realm->lumberyards, realm->barracks,
             realm->walls, realm->infantry, realm->archer, realm->cavalry,
             realm->agriculture, realm->metallurgy, realm->logistics,
             kingdom_army(realm));
}

static void query_detail(const Store *store, const char *kid, Lines *out) {
    Kingdom *realm = store_find((Store *)store, kid);
    if (realm == NULL) {
        lines_push_err(out, "NO_KINGDOM");
        return;
    }
    char buffer[MAX_LINE];
    format_kingdom(realm, buffer, (int)sizeof(buffer));
    lines_pushf(out, "%s", buffer);
}

static void query_list(const Store *store, Lines *out) {
    long long count = store_count(store);
    lines_pushf(out, "LIST %lld", count);
    for (int i = 0; i < store->count; i += 1) {
        const Kingdom *realm = &store->realms[i];
        lines_pushf(out, "KING %s %lld %lld", realm->kid, score_of(realm),
                    realm->territory);
    }
    lines_pushf(out, "END %lld", count);
}

static void query_rank(const Store *store, const Tokens *tokens, Lines *out) {
    if (tokens->count != 3) {
        lines_push_err(out, "BAD_SYNTAX");
        return;
    }
    long long limit = 0;
    int status = int_in_range(tokens->items[2], 1, 1000, &limit);
    if (status != PARSE_OK) {
        lines_push_err(out, status_code(status));
        return;
    }
    if (store->count == 0) {
        lines_pushf(out, "TOTAL 0");
        return;
    }
    rank_lines(store, limit, out);
}

void dispatch_query(const Store *store, const Tokens *tokens, Lines *out) {
    if (tokens->count == 2) {
        char sub[MAX_TOKEN];
        keyword(tokens->items[1], sub, MAX_TOKEN);
        if (strcmp(sub, "stats") == 0) {
            format_stats(store, out);
            return;
        }
        if (strcmp(sub, "list") == 0) {
            query_list(store, out);
            return;
        }
        query_detail(store, tokens->items[1], out);
        return;
    }
    char sub[MAX_TOKEN];
    if (tokens->count >= 2) {
        keyword(tokens->items[1], sub, MAX_TOKEN);
    } else {
        sub[0] = '\0';
    }
    if (tokens->count == 3 && strcmp(sub, "rank") == 0) {
        query_rank(store, tokens, out);
        return;
    }
    lines_push_err(out, "BAD_SYNTAX");
}
