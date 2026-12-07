#include "common.h"

static const char *const SHORT_KEYS[] = {
    "role", "min_skill", "sort", "order", "limit"
};

static bool command_is(const char *command, const char *name) {
    return strcmp(command, name) == 0;
}

static void print_shortlist(Ops *ops, const Pairs *pairs) {
    const char *error = lex_reject_unknown(pairs, SHORT_KEYS, 5);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    const char *role_text = lex_pairs_get(pairs, "role");
    if (role_text == NULL) {
        role_text = TR_ROLE_ANY;
    }
    char role_upper[64];
    if (strlen(role_text) >= sizeof(role_upper)) {
        printf("ERR ROLE\n");
        return;
    }
    size_t i = 0;
    for (; role_text[i] != '\0'; i++) {
        role_upper[i] = (char)toupper((unsigned char)role_text[i]);
    }
    role_upper[i] = '\0';
    char role[8] = TR_ROLE_ANY;
    if (strcmp(role_upper, TR_ROLE_ANY) != 0) {
        if (!dom_normalise_role(role_text, role, sizeof(role))) {
            printf("ERR ROLE\n");
            return;
        }
    }
    IntOut minimum = lex_decode_optional(pairs, "min_skill", 0, 99, 0);
    if (!minimum.ok) {
        printf("%s\n", minimum.error);
        return;
    }
    const char *key = lex_pairs_get(pairs, "sort");
    if (key == NULL) {
        key = "score";
    }
    if (strcmp(key, "score") != 0 && strcmp(key, "skill") != 0 &&
        strcmp(key, "age") != 0 && strcmp(key, "fee") != 0 &&
        strcmp(key, "name") != 0) {
        printf("ERR SORT\n");
        return;
    }
    const char *order = lex_pairs_get(pairs, "order");
    if (order == NULL) {
        order = "desc";
    }
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        printf("ERR ORDER\n");
        return;
    }
    IntOut limit = lex_decode_optional(pairs, "limit", 0, 100, 3);
    if (!limit.ok) {
        printf("%s\n", limit.error);
        return;
    }
    Player ranked[TR_MAX_PLAYERS];
    int count = srch_shortlist(ops->reg, role, minimum.value, key, order,
                               limit.value, ranked, TR_MAX_PLAYERS);
    printf("OK SHORTLIST count=%d\n", count);
    for (int j = 0; j < count; j++) {
        const Player *player = &ranked[j];
        printf("PLAYER id=%s name=%s role=%s age=%" PRId64 " skill=%" PRId64
               " potential=%" PRId64 " fee=%" PRId64 " score=%" PRId64 "\n",
               player->id, player->name, player->role, player->age,
               player->skill, player->potential, player->fee, player->score);
    }
}

static void print_report(Ops *ops, const Pairs *pairs) {
    if (pairs->count > 0) {
        printf("ERR UNKNOWN_ARG\n");
        return;
    }
    if (!ops->initialized) {
        printf("ERR NO_INIT\n");
        return;
    }
    Player snapshot[TR_MAX_PLAYERS];
    int count = reg_snapshot(ops->reg, snapshot, TR_MAX_PLAYERS);
    Metrics metrics;
    met_evaluate(snapshot, count, &metrics);
    char out[512];
    met_render(&metrics, ops->budget, ops->slots, out, sizeof(out));
    printf("%s\n", out);
}

static bool handle_command(Ops *ops, const Request *request) {
    const char *command = request->command;
    if (command_is(command, "EXIT") || command_is(command, "QUIT")) {
        if (request->pairs.count > 0) {
            printf("ERR UNKNOWN_ARG\n");
            return false;
        }
        return true;
    }
    if (command_is(command, "REPORT")) {
        print_report(ops, &request->pairs);
        return false;
    }
    if (!ops->initialized) {
        if (command_is(command, "SIGN") || command_is(command, "TRAIN") ||
            command_is(command, "RELEASE") || command_is(command, "ROLLBACK") ||
            command_is(command, "SHORTLIST")) {
            printf("ERR NO_INIT\n");
            return false;
        }
    }
    char out[512];
    if (command_is(command, "INIT")) {
        ops_init(ops, &request->pairs, out, sizeof(out));
    } else if (command_is(command, "SIGN")) {
        ops_sign(ops, &request->pairs, out, sizeof(out));
    } else if (command_is(command, "TRAIN")) {
        ops_train(ops, &request->pairs, out, sizeof(out));
    } else if (command_is(command, "RELEASE")) {
        ops_release(ops, &request->pairs, out, sizeof(out));
    } else if (command_is(command, "ROLLBACK")) {
        ops_rollback(ops, &request->pairs, out, sizeof(out));
    } else if (command_is(command, "SHORTLIST")) {
        print_shortlist(ops, &request->pairs);
        return false;
    } else {
        printf("ERR UNKNOWN_CMD\n");
        return false;
    }
    printf("%s\n", out);
    return false;
}

int main(void) {
    Registry registry;
    reg_clear(&registry);
    Journal journal;
    jrn_init(&journal);
    Ops ops;
    memset(&ops, 0, sizeof(ops));
    ops.reg = &registry;
    ops.journal = &journal;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Request request;
        StatusCode status = lex_parse_request(line, &request);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status == ST_BAD_ARG) {
            printf("%s\n", request.error);
            continue;
        }
        if (handle_command(&ops, &request)) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
