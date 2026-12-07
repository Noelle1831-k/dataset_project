#include "common.h"

static void print_failure(StatusCode status) {
    printf("ERR %s\n", status_name(status));
}

static bool known_command(const char *command) {
    static const char *const NAMES[] = {
        "SPECIES", "OBSERVE", "UPDATE", "REMOVE", "ROLLBACK",
        "LEADERBOARD", "REPORT", "EXIT", "QUIT"
    };
    for (int i = 0; i < 9; i++) {
        if (strcmp(command, NAMES[i]) == 0) {
            return true;
        }
    }
    return false;
}

static void dispatch(Registry *registry, Journal *journal, const char *command,
                     const KvMap *kv) {
    if (strcmp(command, "SPECIES") == 0) {
        OpResult result = ops_register_species(registry, journal, kv);
        if (result.status != ST_OK) {
            print_failure(result.status);
            return;
        }
        printf("OK SPECIES sid=%s rarity=%" PRId64 "\n",
               result.id, result.value);
        return;
    }
    if (strcmp(command, "OBSERVE") == 0) {
        OpResult result = ops_observe(registry, journal, kv);
        if (result.status != ST_OK) {
            print_failure(result.status);
            return;
        }
        printf("OK OBSERVE oid=%s points=%" PRId64 "\n",
               result.id, result.value);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        OpResult result = ops_update(registry, journal, kv);
        if (result.status != ST_OK) {
            print_failure(result.status);
            return;
        }
        printf("OK UPDATE oid=%s points=%" PRId64 "\n",
               result.id, result.value);
        return;
    }
    if (strcmp(command, "REMOVE") == 0) {
        OpResult result = ops_remove(registry, journal, kv);
        if (result.status != ST_OK) {
            print_failure(result.status);
            return;
        }
        printf("OK REMOVE oid=%s\n", result.id);
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        OpResult result = ops_rollback(registry, journal, kv);
        if (result.status != ST_OK) {
            print_failure(result.status);
            return;
        }
        printf("OK ROLLBACK undone=%" PRId64 " depth=%" PRId64 "\n",
               result.undone, result.depth);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        Filters filters;
        if (srch_parse_filters(kv, true, &filters) != ST_OK) {
            print_failure(ST_BAD_ARG);
            return;
        }
        const Observation *chosen[MAX_OBS];
        int count = srch_select(registry, &filters, chosen, MAX_OBS);
        Summary summary;
        met_summarize(registry, chosen, count, &summary);
        char line[512];
        met_render_report(&summary, line, sizeof(line));
        printf("%s\n", line);
        return;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        const char *limit_text = lex_get(kv, "n");
        if (limit_text == NULL) {
            print_failure(ST_BAD_ARG);
            return;
        }
        int64_t limit = 0;
        if (lex_to_int(limit_text, 1, MAX_LEADERBOARD, &limit) != ST_OK) {
            print_failure(ST_BAD_ARG);
            return;
        }
        KvMap rest;
        memset(&rest, 0, sizeof(rest));
        for (int i = 0; i < kv->count; i++) {
            if (strcmp(kv->items[i].key, "n") != 0) {
                rest.items[rest.count] = kv->items[i];
                rest.count++;
            }
        }
        Filters filters;
        if (srch_parse_filters(&rest, false, &filters) != ST_OK) {
            print_failure(ST_BAD_ARG);
            return;
        }
        RankRow rows[MAX_LEADERBOARD];
        int count = srch_rank(registry, limit, &filters, rows, MAX_LEADERBOARD);
        if (count == 0) {
            print_failure(ST_EMPTY);
            return;
        }
        printf("OK LEADERBOARD count=%d\n", count);
        for (int i = 0; i < count; i++) {
            printf("RANK pos=%d sid=%s name=%s points=%" PRId64
                   " observations=%" PRId64 "\n",
                   i + 1, rows[i].sid, rows[i].name, rows[i].points,
                   rows[i].observations);
        }
        return;
    }
    print_failure(ST_UNKNOWN);
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char raw[4096];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        TokenList tokens;
        int count = lex_split(raw, &tokens);
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        const char *command = tokens.items[0];
        if (!known_command(command)) {
            print_failure(ST_UNKNOWN);
            continue;
        }
        KvMap kv;
        memset(&kv, 0, sizeof(kv));
        StatusCode parsed = lex_parse_kv(&tokens, 1, &kv);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (parsed == ST_OK && kv.count == 0) {
                break;
            }
            print_failure(ST_BAD_ARG);
            continue;
        }
        if (parsed != ST_OK) {
            print_failure(ST_SYNTAX);
            continue;
        }
        dispatch(&registry, &journal, command, &kv);
    }
    return 0;
}
