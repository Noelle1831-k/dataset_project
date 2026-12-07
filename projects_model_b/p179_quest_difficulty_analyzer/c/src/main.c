#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_code(status));
}

static void handle_leaderboard(OperationEngine *engine, const Lexed *line) {
    int64_t limit;
    Quest rows[100];
    size_t total;
    size_t index;
    if (!lex_arity(line, 1)) {
        print_error(ST_SYNTAX);
        return;
    }
    if (!lex_bounded_int(line->fields[0], 1, 100, &limit)) {
        print_error(ST_BAD_ARG);
        return;
    }
    total = srch_leaderboard(&engine->registry, limit, rows);
    printf("LEADERBOARD count=%zu\n", total);
    for (index = 0; index < total; ++index) {
        printf("ROW rank=%zu id=%s score=%" PRId64 " tier=%s\n",
               index + 1, rows[index].qid, dom_score(&rows[index]),
               dom_tier(&rows[index]));
    }
}

static bool dispatch(OperationEngine *engine, const Lexed *line) {
    const char *command = line->command;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (line->field_count > 0) {
            print_error(ST_BAD_ARG);
        }
        return true;
    }
    if (strcmp(command, "REGISTER") == 0) {
        Quest created;
        const StatusCode status = ops_register(engine, line, &created);
        if (status != ST_OK) {
            print_error(status);
        } else {
            printf("OK REGISTER id=%s total=%zu\n",
                   line->fields[0], reg_count(&engine->registry));
        }
        return false;
    }
    if (strcmp(command, "UPDATE") == 0) {
        Quest updated;
        const StatusCode status = ops_update(engine, line, &updated);
        if (status != ST_OK) {
            print_error(status);
        } else {
            printf("OK UPDATE id=%s total=%zu\n",
                   line->fields[0], reg_count(&engine->registry));
        }
        return false;
    }
    if (strcmp(command, "REMOVE") == 0) {
        Quest removed;
        const StatusCode status = ops_remove(engine, line, &removed);
        if (status != ST_OK) {
            print_error(status);
        } else {
            printf("OK REMOVE id=%s total=%zu\n",
                   line->fields[0], reg_count(&engine->registry));
        }
        return false;
    }
    if (strcmp(command, "EVAL") == 0) {
        Quest quest;
        bool alert = false;
        const StatusCode status = ops_evaluate(engine, line, &quest, &alert);
        if (status != ST_OK) {
            print_error(status);
        } else {
            printf("EVAL %s score=%" PRId64 " tier=%s advice=%s alert=%s\n",
                   quest.qid, dom_score(&quest), dom_tier(&quest),
                   dom_advice(&quest), alert ? "YES" : "NO");
        }
        return false;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t undone = 0;
        const StatusCode status = ops_rollback(engine, line, &undone);
        if (status != ST_OK) {
            print_error(status);
        } else {
            printf("OK ROLLBACK undone=%" PRId64 " quests=%zu\n",
                   undone, reg_count(&engine->registry));
        }
        return false;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        handle_leaderboard(engine, line);
        return false;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (line->field_count > 0) {
            print_error(ST_SYNTAX);
        } else {
            Summary summary;
            char rendered[1024];
            met_summarize(&engine->registry, &summary);
            met_format(&summary, rendered, sizeof(rendered));
            printf("%s\n", rendered);
        }
        return false;
    }
    print_error(ST_UNKNOWN);
    return false;
}

int main(void) {
    OperationEngine engine;
    char raw[QUEST_LINE_MAX];
    ops_init(&engine);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Lexed line;
        if (!lex_read(raw, &line)) {
            continue;
        }
        if (dispatch(&engine, &line)) {
            break;
        }
    }
    return 0;
}
