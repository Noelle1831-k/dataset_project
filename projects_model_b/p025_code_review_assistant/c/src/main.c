#include "common.h"

static const char *const REPORT_KEYS[] = {"mode", "top", "issue", NULL};

static bool line_blank(const char *line) {
    for (size_t i = 0; line[i] != '\0'; i++) {
        if (!isspace((unsigned char)line[i])) return false;
    }
    return true;
}

static StatusCode render_report(OperationEngine *engine, const Args *args) {
    StatusCode status = lex_only(args, REPORT_KEYS);
    if (status != ST_OK) return status;
    const char *mode = lex_get(args, "mode");
    if (mode == NULL) return ST_BAD_ARG;
    if (strcmp(mode, "summary") == 0) {
        if (lex_has(args, "top") || lex_has(args, "issue")) return ST_BAD_ARG;
        Summary summary;
        met_summary(&engine->registry, engine->journal.revision, &summary);
        met_render(&summary);
    } else if (strcmp(mode, "leaderboard") == 0) {
        if (lex_has(args, "issue")) return ST_BAD_ARG;
        int64_t top = 0;
        status = lex_int(lex_get(args, "top") == NULL ? "5" : lex_get(args, "top"), 1, 100, &top);
        if (status != ST_OK) return status;
        RankRow rows[MAX_FILES];
        int count = 0;
        status = srch_rank(&engine->registry, top, rows, &count);
        if (status != ST_OK) return status;
        for (int i = 0; i < count; i++) {
            printf("RANK %d file=%s open=%d risk=%" PRId64 "\n", i + 1, rows[i].file_id, rows[i].open, rows[i].risk);
        }
        printf("END RANKS=%d\n", count);
    } else if (strcmp(mode, "inspect") == 0) {
        if (lex_has(args, "top")) return ST_BAD_ARG;
        const char *issue_id = lex_get(args, "issue");
        if (issue_id == NULL) return ST_BAD_ARG;
        IssueRec *record = reg_issue(&engine->registry, issue_id);
        if (record == NULL) return ST_NOT_FOUND;
        met_inspect(record);
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

static StatusCode dispatch(OperationEngine *engine, const Args *args, IssueRec *selected) {
    if (strcmp(args->command, "REGISTER") == 0) return ops_register(engine, args);
    if (strcmp(args->command, "RAISE") == 0) return ops_raise(engine, args);
    if (strcmp(args->command, "AMEND") == 0) return ops_amend(engine, args);
    if (strcmp(args->command, "REMOVE") == 0) return ops_remove(engine, args);
    if (strcmp(args->command, "ROLLBACK") == 0) return ops_rollback(engine, args);
    if (strcmp(args->command, "FILTER") == 0) {
        int count = 0;
        StatusCode status = srch_filter(&engine->registry, args, selected, &count);
        if (status != ST_OK) return status;
        for (int i = 0; i < count; i++) {
            printf("FIND issue=%s file=%s rule=%s severity=%s line=%" PRId64 "\n",
                   selected[i].id, selected[i].file_id, selected[i].rule, selected[i].severity, selected[i].line);
        }
        printf("END FIND count=%d\n", count);
        return ST_OK;
    }
    if (strcmp(args->command, "REPORT") == 0) return render_report(engine, args);
    return ST_COMMAND;
}

int main(void) {
    OperationEngine engine;
    memset(&engine, 0, sizeof(engine));
    if (jrn_init(&engine.journal) != ST_OK) {
        printf("ERR FULL\n");
        return 0;
    }
    IssueRec selected[MAX_ISSUES];
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (line_blank(line)) continue;
        Args args;
        StatusCode status = lex_parse(line, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code_name(status));
            continue;
        }
        if (args.command[0] == '\0') continue;
        if (strcmp(args.command, "EXIT") == 0 || strcmp(args.command, "QUIT") == 0) {
            if (args.count > 0) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        status = dispatch(&engine, &args, selected);
        if (status != ST_OK) printf("ERR %s\n", st_code_name(status));
    }
    jrn_free(&engine.journal);
    return 0;
}
