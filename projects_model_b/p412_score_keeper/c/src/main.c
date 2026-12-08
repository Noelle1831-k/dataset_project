#include "common.h"

void lb_clear(LineBuffer *out) {
    out->count = 0;
    for (int index = 0; index < RESULT_CAP; ++index) {
        out->lines[index][0] = '\0';
    }
}

void lb_add(LineBuffer *out, const char *format, ...) {
    if (out->count >= RESULT_CAP) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], LINE_CAP, format, args);
    va_end(args);
    out->count += 1;
}

void route_command(const char *command, const Args *args, OpsContext *ctx,
                   LineBuffer *out, bool *stop) {
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (args->count > 0) {
            lb_add(out, "ERR SYNTAX");
        } else {
            *stop = true;
        }
    } else if (strcmp(command, "REGISTER") == 0) {
        ops_register(ctx, args, out);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(ctx, args, out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(ctx, args, out);
    } else if (strcmp(command, "FILTER") == 0) {
        srch_filter(ctx->registry, args, out);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        srch_leaderboard(ctx->registry, args, out);
    } else if (strcmp(command, "REPORT") == 0) {
        if (args->count > 0) {
            lb_add(out, "ERR ARG");
            return;
        }
        const Team *teams[MAX_TEAMS];
        int count = reg_collect(ctx->registry, teams, MAX_TEAMS);
        MetricStats stats = met_compute(teams, count, jrn_history(ctx->journal));
        char report[LINE_CAP];
        met_render(&stats, report, sizeof(report));
        lb_add(out, "%s", report);
    } else {
        lb_add(out, "ERR SYNTAX");
    }
}

static bool blank_line(const char *line) {
    for (const char *cursor = line; *cursor != '\0'; ++cursor) {
        if (!isspace((unsigned char)*cursor)) {
            return false;
        }
    }
    return true;
}

int main(void) {
    Registry registry;
    Journal journal;
    memset(&registry, 0, sizeof(registry));
    memset(&journal, 0, sizeof(journal));
    OpsContext ctx = {&registry, &journal};
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (blank_line(line)) {
            continue;
        }
        LexResult parsed;
        LineBuffer out;
        bool stop = false;
        lb_clear(&out);
        if (!lex_line(line, &parsed)) {
            lb_add(&out, "ERR SYNTAX");
        } else {
            route_command(parsed.command, &parsed.args, &ctx, &out, &stop);
        }
        for (int index = 0; index < out.count; ++index) {
            fputs(out.lines[index], stdout);
            fputc('\n', stdout);
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
