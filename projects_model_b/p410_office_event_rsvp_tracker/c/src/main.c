#include "common.h"

static bool command_is(const char *command, const char *expected) {
    while (*command != '\0' && *expected != '\0') {
        if (toupper((unsigned char)*command) != toupper((unsigned char)*expected)) {
            return false;
        }
        command++;
        expected++;
    }
    return *command == '\0' && *expected == '\0';
}

static void print_error(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG:
            printf("ERR ARG\n");
            break;
        case ST_NOT_FOUND:
            printf("ERR NOT_FOUND\n");
            break;
        case ST_EMPTY:
            printf("ERR EMPTY\n");
            break;
        case ST_EXISTS:
            printf("ERR EXISTS\n");
            break;
        case ST_FULL:
            printf("ERR FULL\n");
            break;
        default:
            printf("ERR INTERNAL\n");
            break;
    }
}

static void route(char *line, Registry *registry, Journal *journal, bool *stop) {
    Tokens tokens;
    if (!lex_tokenize(line, &tokens)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (tokens.n == 0) {
        return;
    }
    if (command_is(tokens.items[0], "EXIT") || command_is(tokens.items[0], "QUIT")) {
        *stop = true;
        return;
    }
    Pairs pairs;
    if (!lex_parse_pairs(&tokens, &pairs)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (command_is(tokens.items[0], "CREATE")) {
        const char *const keys[] = {"event", "capacity"};
        if (!lex_require_keys(&pairs, keys, 2)) {
            printf("ERR ARG\n");
            return;
        }
        const char *id = lex_value(&pairs, "event");
        int64_t capacity = 0;
        if (!lex_valid_id(id) || !lex_parse_int(lex_value(&pairs, "capacity"),
                                                1, 100000, &capacity)) {
            printf("ERR ARG\n");
            return;
        }
        StatusCode status = ops_create(registry, id, capacity);
        if (status != ST_OK) {
            print_error(status);
            return;
        }
        jrn_discard(journal, id);
        if (!jrn_record(journal, id, NULL, false)) {
            printf("ERR INTERNAL\n");
            return;
        }
        printf("OK event=%s capacity=%" PRId64 "\n", id, capacity);
    } else if (command_is(tokens.items[0], "RSVP")) {
        const char *const keys[] = {"event", "guest", "status"};
        if (!lex_require_keys(&pairs, keys, 3)) {
            printf("ERR ARG\n");
            return;
        }
        const char *id = lex_value(&pairs, "event");
        const char *guest = lex_value(&pairs, "guest");
        const char *status = lex_value(&pairs, "status");
        if (!lex_valid_id(id) || !lex_valid_id(guest) || !lex_valid_status(status)) {
            printf("ERR ARG\n");
            return;
        }
        Event snapshot;
        bool has_snapshot = false;
        StatusCode code = ops_rsvp(registry, id, guest, status, &snapshot, &has_snapshot);
        if (code != ST_OK) {
            print_error(code);
            return;
        }
        jrn_record(journal, id, &snapshot, has_snapshot);
        printf("OK event=%s guest=%s status=%s\n", id, guest, status);
    } else if (command_is(tokens.items[0], "CANCEL")) {
        const char *const keys[] = {"event", "guest"};
        if (!lex_require_keys(&pairs, keys, 2)) {
            printf("ERR ARG\n");
            return;
        }
        const char *id = lex_value(&pairs, "event");
        const char *guest = lex_value(&pairs, "guest");
        if (!lex_valid_id(id) || !lex_valid_id(guest)) {
            printf("ERR ARG\n");
            return;
        }
        Event snapshot;
        bool has_snapshot = false;
        StatusCode code = ops_cancel(registry, id, guest, &snapshot, &has_snapshot);
        if (code != ST_OK) {
            print_error(code);
            return;
        }
        jrn_record(journal, id, &snapshot, has_snapshot);
        printf("OK event=%s guest=%s\n", id, guest);
    } else if (command_is(tokens.items[0], "ROLLBACK")) {
        const char *const keys[] = {"event", "steps"};
        if (!lex_require_keys(&pairs, keys, 2)) {
            printf("ERR ARG\n");
            return;
        }
        const char *id = lex_value(&pairs, "event");
        int64_t steps = 0;
        if (!lex_valid_id(id) || !lex_parse_int(lex_value(&pairs, "steps"),
                                                1, 200, &steps)) {
            printf("ERR ARG\n");
            return;
        }
        int restored = 0;
        StatusCode code = jrn_rollback(registry, journal, id, (int)steps, &restored);
        if (code != ST_OK) {
            print_error(code);
            return;
        }
        printf("OK event=%s count=%d\n", id, restored);
    } else if (command_is(tokens.items[0], "FILTER")) {
        const char *const keys[] = {"event", "status"};
        if (!lex_require_keys(&pairs, keys, 2)) {
            printf("ERR ARG\n");
            return;
        }
        const char *id = lex_value(&pairs, "event");
        const char *status = lex_value(&pairs, "status");
        if (!lex_valid_id(id) || !lex_valid_status(status)) {
            printf("ERR ARG\n");
            return;
        }
        char names[MAX_GUESTS][ID_SIZE];
        int count = 0;
        StatusCode code = srch_filter(registry, id, status, names, &count);
        if (code != ST_OK) {
            print_error(code);
        } else if (count == 0) {
            printf("OK count=0\n");
        } else {
            for (int index = 0; index < count; index++) {
                printf("guest=%s status=%s\n", names[index], status);
            }
        }
    } else if (command_is(tokens.items[0], "REPORT")) {
        const char *const keys[] = {"event"};
        if (!lex_require_keys(&pairs, keys, 1)) {
            printf("ERR ARG\n");
            return;
        }
        const char *id = lex_value(&pairs, "event");
        if (!lex_valid_id(id)) {
            printf("ERR ARG\n");
            return;
        }
        Event *event = reg_find(registry, id);
        if (event == NULL) {
            printf("ERR NOT_FOUND\n");
            return;
        }
        char buffer[512];
        met_format_report(event, buffer, sizeof(buffer));
        printf("%s\n", buffer);
    } else if (command_is(tokens.items[0], "LEADERBOARD")) {
        if (!lex_require_keys(&pairs, NULL, 0)) {
            printf("ERR ARG\n");
            return;
        }
        LeaderRow rows[MAX_EVENTS];
        int count = 0;
        srch_leaderboard(registry, rows, &count);
        if (count == 0) {
            printf("ERR EMPTY\n");
            return;
        }
        int shown = count > 3 ? 3 : count;
        for (int index = 0; index < shown; index++) {
            char buffer[256];
            met_format_rank(index + 1, &rows[index], buffer, sizeof(buffer));
            printf("%s\n", buffer);
        }
    } else {
        printf("ERR COMMAND\n");
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    if (!jrn_init(&journal)) {
        return 1;
    }
    char line[2048];
    bool stop = false;
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        route(line, &registry, &journal, &stop);
    }
    jrn_free(&journal);
    return 0;
}
