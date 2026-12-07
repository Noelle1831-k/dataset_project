#include "common.h"

static void main_dispatch(const Request *request, Registry *registry,
                          Journal *journal, Output *out) {
    if (request->verb == VERB_REGISTER) {
        ops_register(request, registry, journal, out);
    } else if (request->verb == VERB_UPDATE) {
        ops_update(request, registry, journal, out);
    } else if (request->verb == VERB_REMOVE) {
        ops_remove(request, registry, journal, out);
    } else if (request->verb == VERB_ROLLBACK) {
        ops_rollback(request, registry, journal, out);
    } else if (request->verb == VERB_FILTER) {
        srch_filter(registry, request, out);
    } else if (request->verb == VERB_LEADERBOARD) {
        srch_leaderboard(registry, request, out);
    } else if (request->has_id) {
        Profile *profile = reg_get(registry, request->id);
        if (profile == NULL) {
            met_add(out, "ERR NOT_FOUND");
        } else {
            met_profile_report(profile, registry, out);
        }
    } else {
        met_aggregate_report(registry, out);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    if (reg_init(&registry) != 0 || jrn_init(&journal) != 0) {
        reg_free(&registry);
        jrn_free(&journal);
        printf("ERR SYNTAX\n");
        return 0;
    }
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        Request request;
        const char *error = "SYNTAX";
        ParseKind kind = lex_parse(line, &request, &error);
        if (kind == PARSE_BLANK) {
            continue;
        }
        if (kind == PARSE_INVALID) {
            printf("ERR %s\n", error);
            continue;
        }
        if (request.verb == VERB_EXIT || request.verb == VERB_QUIT) {
            printf("OK EXIT\n");
            break;
        }
        Output out;
        out.count = 0;
        main_dispatch(&request, &registry, &journal, &out);
        for (int index = 0; index < out.count; ++index) {
            printf("%s\n", out.lines[index]);
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
