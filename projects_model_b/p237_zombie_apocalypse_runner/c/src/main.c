#include "common.h"

#define REPORT_DEFAULT_TOP 5

static StatusCode dispatch(OpsContext *ctx, const Decoded *command,
                           char *out, size_t cap) {
    const char *name = command->command;
    const Args *args = &command->args;
    HitList hits;
    Summary summary;
    Runner *runner;
    if (strcmp(name, "DEPLOY") == 0) {
        return ops_deploy(ctx, args->runner, args->archetype, args->pace,
                          args->health, out, cap);
    }
    if (strcmp(name, "TICK") == 0) {
        return ops_tick(ctx, args->n, out, cap);
    }
    if (strcmp(name, "RESTOCK") == 0) {
        return ops_restock(ctx, args->runner, args->units, out, cap);
    }
    if (strcmp(name, "ENGAGE") == 0) {
        return ops_engage(ctx, args->runner, args->zombies, out, cap);
    }
    if (strcmp(name, "ROLLBACK") == 0) {
        return ops_rollback(ctx, args->steps, out, cap);
    }
    if (strcmp(name, "FILTER") == 0) {
        srch_filter(ctx->registry, args, &hits);
        met_render_filter(&hits, out, cap);
        return ST_OK;
    }
    if (strcmp(name, "REPORT") == 0) {
        int64_t top = args->has_top ? args->top : REPORT_DEFAULT_TOP;
        summary = met_summarize(ctx->registry);
        srch_leaderboard(ctx->registry, top, &hits);
        met_render_report(&summary, &hits, out, cap);
        return ST_OK;
    }
    if (strcmp(name, "INSPECT") == 0) {
        runner = reg_get(ctx->registry, args->runner);
        if (runner == NULL) {
            return ST_NOT_FOUND;
        }
        met_render_inspect(runner, out, cap);
        return ST_OK;
    }
    return ST_UNKNOWN_COMMAND;
}

int main(void) {
    static Registry registry;
    static Journal journal;
    OpsContext ctx;
    char line[LINE_CAP];
    char out[OUT_CAP];
    reg_init(&registry);
    jrn_init(&journal);
    ctx.registry = &registry;
    ctx.journal = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *start = line;
        char *end = line;
        Decoded command;
        StatusCode status;
        while (*start != '\0' && isspace((unsigned char)*start)) {
            start += 1;
        }
        end = start + strlen(start);
        while (end > start && isspace((unsigned char)end[-1])) {
            end -= 1;
        }
        *end = '\0';
        if (*start == '\0') {
            continue;
        }
        status = lex_decode(start, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        if (strcmp(command.command, "EXIT") == 0 ||
            strcmp(command.command, "QUIT") == 0) {
            break;
        }
        status = dispatch(&ctx, &command, out, sizeof(out));
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        printf("%s\n", out);
    }
    return 0;
}
