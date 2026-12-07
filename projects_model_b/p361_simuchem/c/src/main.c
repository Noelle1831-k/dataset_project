#include "common.h"

static const char *REPORT_KEYS[] = {"mode", "k", "min", "max"};
static const char *MODE_ONLY[] = {"mode"};
static const char *TOP_KEYS[] = {"mode", "k"};
static const char *RANGE_KEYS[] = {"mode", "min", "max"};
static const char *MODES[] = {"summary", "top", "range", "stats"};

static const char *status_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG:
            return "ARG";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_EMPTY:
            return "EMPTY";
        case ST_DUPLICATE:
            return "DUPLICATE";
        case ST_STATE:
            return "STATE";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_COMMAND:
            return "COMMAND";
        case ST_RANGE:
            return "RANGE";
        default:
            return "INTERNAL";
    }
}

static StatusCode report_command(const Request *request, Registry *registry,
                                 Lines *out) {
    StatusCode status = lex_require_keys(request, REPORT_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    char mode[16];
    status = lex_mode(request, MODES, 4, mode);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(mode, "summary") == 0) {
        status = lex_require_keys(request, MODE_ONLY, 1);
        if (status == ST_OK) {
            met_summary_lines(registry->items, registry->count,
                              reg_total_runs(registry), out);
        }
        return status;
    }
    if (strcmp(mode, "stats") == 0) {
        status = lex_require_keys(request, MODE_ONLY, 1);
        if (status == ST_OK) {
            met_stats_lines(registry->items, registry->count, out);
        }
        return status;
    }
    if (strcmp(mode, "top") == 0) {
        status = lex_require_keys(request, TOP_KEYS, 2);
        if (status != ST_OK) {
            return status;
        }
        int k = 0;
        status = lex_int_opt(request, "k", 1, 100, 5, &k);
        if (status == ST_OK) {
            met_top_lines(registry->items, registry->count, k, out);
        }
        return status;
    }
    status = lex_require_keys(request, RANGE_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    int low = 0;
    int high = 0;
    status = lex_int_opt(request, "min", 0, 10000, 0, &low);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int_opt(request, "max", 0, 10000, 10000, &high);
    if (status != ST_OK) {
        return status;
    }
    if (low > high) {
        return ST_RANGE;
    }
    met_range_lines(registry->items, registry->count, low, high, out);
    return ST_OK;
}

static StatusCode dispatch(Engine *engine, const Request *request, Lines *out) {
    if (strcmp(request->command, "DEFINE") == 0) {
        return ops_define(engine, request, out);
    }
    if (strcmp(request->command, "RUN") == 0) {
        return ops_run(engine, request, out);
    }
    if (strcmp(request->command, "UPDATE") == 0) {
        return ops_update(engine, request, out);
    }
    if (strcmp(request->command, "REMOVE") == 0) {
        return ops_remove(engine, request, out);
    }
    if (strcmp(request->command, "ROLLBACK") == 0) {
        return ops_rollback(engine, request, out);
    }
    return ST_COMMAND;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    Engine engine = {&registry, &journal};
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Request request;
        StatusCode status = lex_tokenize(line, &request);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status == ST_OK &&
            (strcmp(request.command, "EXIT") == 0 ||
             strcmp(request.command, "QUIT") == 0)) {
            status = request.field_count == 0 ? ST_OK : ST_BAD_ARG;
            if (status == ST_OK) {
                break;
            }
        }
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        Lines out;
        txt_init(&out);
        if (strcmp(request.command, "REPORT") == 0) {
            status = report_command(&request, &registry, &out);
        } else {
            status = dispatch(&engine, &request, &out);
        }
        if (status == ST_OK) {
            for (int index = 0; index < out.count; ++index) {
                printf("%s\n", out.items[index]);
            }
        } else {
            printf("ERR %s\n", status_name(status));
        }
        txt_free(&out);
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
