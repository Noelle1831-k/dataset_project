#include "common.h"

static void trim_line(char *line) {
    size_t len = strlen(line);
    while (len > 0 && isspace((unsigned char)line[len - 1])) {
        line[--len] = '\0';
    }
    {
        size_t start = 0;
        while (line[start] != '\0' && isspace((unsigned char)line[start])) {
            ++start;
        }
        if (start > 0) {
            memmove(line, line + start, len - start + 1);
        }
    }
}

static bool is_mutating(const char *cmd) {
    return strcmp(cmd, "ADD") == 0 || strcmp(cmd, "UPDATE") == 0 ||
           strcmp(cmd, "REMOVE") == 0;
}

static StatusCode run_mutation(OperationEngine *engine, Journal *journal,
                               const ParseResult *request, char *out, size_t cap) {
    DomTask task;
    int detached = 0;
    int version;
    StatusCode code;
    if (!jrn_can_record(journal)) {
        return ST_LIMIT;
    }
    if (strcmp(request->cmd, "ADD") == 0) {
        code = ops_add(engine, request, &task);
    } else if (strcmp(request->cmd, "UPDATE") == 0) {
        code = ops_update(engine, request, &task);
    } else {
        code = ops_remove(engine, request, &task, &detached);
    }
    if (code != ST_OK) {
        return code;
    }
    code = jrn_record(journal, engine->reg);
    if (code != ST_OK) {
        return code;
    }
    version = jrn_version(journal);
    if (strcmp(request->cmd, "REMOVE") == 0) {
        snprintf(out, cap, "OK REMOVE id=%s detached=%d version=%d", task.id, detached, version);
    } else {
        snprintf(out, cap, "OK %s id=%s version=%d", request->cmd, task.id, version);
    }
    return ST_OK;
}

static StatusCode dispatch(OperationEngine *engine, Journal *journal,
                           const ParseResult *request, char *out, size_t cap, bool *stop) {
    int i;
    if (strcmp(request->cmd, "EXIT") == 0 || strcmp(request->cmd, "QUIT") == 0) {
        if (request->nvalues > 0) {
            return ST_BAD_ARG;
        }
        *stop = true;
        return ST_OK;
    }
    if (is_mutating(request->cmd)) {
        return run_mutation(engine, journal, request, out, cap);
    }
    if (strcmp(request->cmd, "SCHEDULE") == 0) {
        Plan plan;
        StatusCode code;
        if (request->nvalues > 0) return ST_BAD_ARG;
        code = ops_schedule(engine, &plan);
        if (code != ST_OK) return code;
        met_format_plan(&plan, out, cap);
        return ST_OK;
    }
    if (strcmp(request->cmd, "FILTER") == 0) {
        char ids[MAX_TASKS][MAX_ID + 1];
        int nids = 0;
        StatusCode code = ops_filter(engine, request, ids, &nids);
        if (code != ST_OK) return code;
        met_format_filter(ids, nids, out, cap);
        return ST_OK;
    }
    if (strcmp(request->cmd, "REPORT") == 0) {
        if (request->nvalues > 0) return ST_BAD_ARG;
        return ops_report(engine, jrn_version(journal), out, cap);
    }
    if (strcmp(request->cmd, "ROLLBACK") == 0) {
        int64_t target = 0;
        int version = 0;
        StatusCode code;
        if (request->nvalues != 1 || strcmp(request->keys[0], "version") != 0) {
            return ST_BAD_ARG;
        }
        if (!lex_decode_int(request->vals[0], 0, jrn_version(journal), &target)) {
            return ST_BAD_ARG;
        }
        if (!jrn_can_record(journal)) return ST_LIMIT;
        code = ops_rollback(engine, journal, (int)target, &version);
        if (code != ST_OK) return code;
        snprintf(out, cap, "ROLLBACK restored=%d version=%d", (int)target, version);
        return ST_OK;
    }
    for (i = 0; i < request->nvalues; ++i) {
        (void)request->keys[i];
    }
    return ST_COMMAND;
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char line[MAX_LINE];
    StatusCode init;
    reg_init(&registry);
    init = jrn_init(&journal);
    if (init != ST_OK) {
        return 1;
    }
    engine.reg = &registry;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParseResult request;
        StatusCode code;
        char out[1024];
        bool stop = false;
        trim_line(line);
        if (line[0] == '\0') continue;
        request = lex_parse_line(line);
        if (request.cmd[0] == '\0' && request.error[0] == '\0') continue;
        if (request.error[0] != '\0') {
            printf("ERR %s\n", request.error);
            continue;
        }
        code = dispatch(&engine, &journal, &request, out, sizeof(out), &stop);
        if (code == ST_OK) {
            if (out[0] != '\0' && !stop) {
                printf("%s\n", out);
            }
        } else {
            printf("ERR %s\n", dom_code(code));
        }
        if (stop) break;
    }
    jrn_free(&journal);
    return 0;
}
