#include "common.h"

static void dispatch(const ParsedLine *parsed, OperationEngine *engine,
                     Document *snapshot, OpResult *out)
{
    int count;
    if (strcmp(parsed->verb, "CREATE") == 0) {
        ops_create(engine, &parsed->args, out);
    } else if (strcmp(parsed->verb, "EDIT") == 0) {
        ops_edit(engine, &parsed->args, out);
    } else if (strcmp(parsed->verb, "UNDO") == 0) {
        ops_undo(engine, &parsed->args, out);
    } else if (strcmp(parsed->verb, "REMOVE") == 0) {
        ops_remove(engine, &parsed->args, out);
    } else if (strcmp(parsed->verb, "SEARCH") == 0) {
        count = reg_ordered(engine->registry, snapshot, REG_CAP);
        srch_search(snapshot, count, &parsed->args, out);
    } else if (strcmp(parsed->verb, "REPORT") == 0) {
        met_report(engine->registry, engine->journal, &parsed->args, out);
    } else if (strcmp(parsed->verb, "LEADERBOARD") == 0) {
        count = reg_ordered(engine->registry, snapshot, REG_CAP);
        srch_leaderboard(snapshot, count, &parsed->args, out);
    } else {
        result_err(out, "SYNTAX");
    }
}

int main(void)
{
    char line[4096];
    ParsedLine parsed;
    OpResult result;
    Registry *registry = (Registry *)calloc(1, sizeof(Registry));
    JournalLog *journal = (JournalLog *)calloc(1, sizeof(JournalLog));
    Document *snapshot = (Document *)malloc((size_t)REG_CAP * sizeof(Document));
    OperationEngine engine;
    if (registry == NULL || journal == NULL || snapshot == NULL) {
        free(registry);
        free(journal);
        free(snapshot);
        return 1;
    }
    engine.registry = registry;
    engine.journal = journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (strspn(line, " \t\r\n") == strlen(line)) {
            continue;
        }
        if (!lex_parse_line(line, &parsed)) {
            printf("ERR %s\n", parsed.code);
            continue;
        }
        if (strcmp(parsed.verb, "EXIT") == 0 || strcmp(parsed.verb, "QUIT") == 0) {
            break;
        }
        memset(&result, 0, sizeof(result));
        dispatch(&parsed, &engine, snapshot, &result);
        if (result.ok) {
            for (int index = 0; index < result.nlines; index += 1) {
                printf("%s\n", result.lines[index]);
            }
        } else {
            printf("ERR %s\n", result.code);
        }
    }
    free(registry);
    free(journal);
    free(snapshot);
    return 0;
}
