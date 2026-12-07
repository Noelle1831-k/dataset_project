#include "common.h"

static void dispatch(Registry *registry, Journal *journal, int64_t *sequence,
                     LexLine *line, Reply *reply, bool *stop)
{
    *stop = false;
    if (strcmp(line->command, "QUIT") == 0 || strcmp(line->command, "EXIT") == 0) {
        if (line->count > 0) {
            rpl_add(reply, "ERR ARG");
        } else {
            *stop = true;
        }
        return;
    }
    if (strcmp(line->command, "INIT") == 0) {
        ops_initialize(registry, journal, sequence, line, reply);
        return;
    }
    if (strcmp(line->command, "ROLL") == 0) {
        if (line->count > 0) {
            rpl_add(reply, "ERR ARG");
        } else {
            ops_roll(registry, journal, sequence, reply);
        }
        return;
    }
    if (strcmp(line->command, "UNDO") == 0) {
        if (line->count > 0) {
            rpl_add(reply, "ERR ARG");
        } else {
            ops_undo(registry, journal, sequence, reply);
        }
        return;
    }
    if (strcmp(line->command, "STATE") == 0) {
        if (line->count > 0) {
            rpl_add(reply, "ERR ARG");
        } else {
            ops_state(registry, reply);
        }
        return;
    }
    if (strcmp(line->command, "FILTER") == 0) {
        FilterSpec spec;
        char error[8];
        if (!registry->ready) {
            rpl_add(reply, "ERR STATE");
            return;
        }
        if (srch_parse_filter(line, &spec, error) != ST_OK) {
            char text[32];
            snprintf(text, sizeof(text), "ERR %s", error);
            rpl_add(reply, text);
            return;
        }
        if (!srch_validate(&spec, (int)registry->config.players)) {
            rpl_add(reply, "ERR RANGE");
            return;
        }
        size_t capacity = registry->count == 0 ? 1 : registry->count;
        DomRoll *selected = malloc(capacity * sizeof(DomRoll));
        if (selected == NULL) {
            rpl_add(reply, "ERR STATE");
            return;
        }
        size_t count = srch_select(registry, &spec, selected, capacity);
        srch_render(selected, count, reply);
        free(selected);
        return;
    }
    if (strcmp(line->command, "STATS") == 0) {
        if (line->count > 0) {
            rpl_add(reply, "ERR ARG");
        } else if (!registry->ready) {
            rpl_add(reply, "ERR STATE");
        } else if (reg_count(registry) == 0) {
            rpl_add(reply, "ERR EMPTY");
        } else {
            met_render_stats(registry->rolls, registry->count,
                             (int)registry->config.players, reply);
        }
        return;
    }
    rpl_add(reply, "ERR CMD");
}

static int run(void)
{
    Registry registry;
    Journal journal;
    int64_t sequence = 0;
    char line[2048];

    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexLine parsed;
        StatusCode status = lex_tokenize(line, &parsed);
        if (status == ST_EMPTY) {
            continue;
        }
        Reply reply;
        rpl_init(&reply);
        if (status != ST_OK) {
            rpl_add(&reply, "ERR SYNTAX");
        } else {
            bool stop = false;
            dispatch(&registry, &journal, &sequence, &parsed, &reply, &stop);
            if (stop) {
                rpl_free(&reply);
                break;
            }
        }
        for (size_t i = 0; i < reply.count; i++) {
            printf("%s\n", reply.rows[i]);
        }
        rpl_free(&reply);
    }
    reg_dispose(&registry);
    jrn_dispose(&journal);
    return 0;
}

int main(void)
{
    return run();
}
