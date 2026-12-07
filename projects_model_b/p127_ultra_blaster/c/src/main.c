#include "common.h"

static void run_report(Engine *engine, const LexLine *line) {
    Query query;
    DomEnemy enemies[REG_MAX];
    DomEnemy matching[REG_MAX];
    char output[512];
    char error[64];
    int total;
    int matched;
    int shown;
    Metrics metrics;
    if (!engine->active) {
        puts("ERR STATE");
        return;
    }
    if (srch_parse(&query, line, error, sizeof(error)) != ST_OK) {
        puts(error);
        return;
    }
    total = reg_ordered(&engine->registry, enemies);
    matched = srch_matches(&query, enemies, total, matching);
    srch_sort(&query, matching, matched);
    shown = matched;
    if (query.limit < (int64_t)shown) {
        shown = (int)query.limit;
    }
    met_summarize(enemies, total, &metrics);
    met_header(output, sizeof(output), &engine->world, &metrics,
               (int64_t)matched, (int64_t)shown);
    puts(output);
    for (int index = 0; index < shown; index += 1) {
        met_row(output, sizeof(output), &matching[index]);
        puts(output);
    }
}

int main(void) {
    Engine engine;
    char raw[1024];
    char output[512];
    ops_init_engine(&engine);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        StatusCode status = ST_OK;
        int parsed = lex_tokenize(raw, &line);
        if (parsed == 0) {
            continue;
        }
        if (parsed < 0) {
            puts("ERR SYNTAX");
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            break;
        }
        if (strcmp(line.command, "INIT") == 0) {
            status = ops_init(&engine, &line, output, sizeof(output));
            puts(output);
        } else if (strcmp(line.command, "DEPLOY") == 0) {
            status = ops_deploy(&engine, &line, output, sizeof(output));
            puts(output);
        } else if (strcmp(line.command, "FIRE") == 0) {
            status = ops_fire(&engine, &line, output, sizeof(output));
            puts(output);
        } else if (strcmp(line.command, "BOOST") == 0) {
            status = ops_boost(&engine, &line, output, sizeof(output));
            puts(output);
        } else if (strcmp(line.command, "STEP") == 0) {
            status = ops_step(&engine, &line, output, sizeof(output));
            puts(output);
        } else if (strcmp(line.command, "UNDO") == 0) {
            status = ops_undo(&engine, &line, output, sizeof(output));
            puts(output);
        } else if (strcmp(line.command, "REPORT") == 0) {
            run_report(&engine, &line);
        } else {
            puts("ERR UNKNOWN");
        }
        if (status == ST_EMPTY) {
            break;
        }
    }
    jrn_free(&engine.journal);
    return 0;
}
