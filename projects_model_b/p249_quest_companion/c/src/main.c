#include "common.h"

static void report_error(const ErrCode *err) {
    printf("ERR %s\n", err->code == NULL ? "CMD" : err->code);
}

static int inspect_quest(Registry *reg, Journal *journal, const LexedLine *line,
                         ErrCode *err) {
    const Field *field;
    Quest *quest;
    Line output;
    if (line->field_count != 1 || lex_find_field(line, "id") == NULL) {
        fail_with(err, "ARG");
        return 0;
    }
    field = lex_find_field(line, "id");
    if (!lex_valid_token(field->value, QC_MAX_ID, false)) {
        fail_with(err, "ID");
        return 0;
    }
    quest = reg_get(reg, field->value);
    if (quest == NULL) {
        fail_with(err, "NOT_FOUND");
        return 0;
    }
    met_render_quest(quest, jrn_history_size(journal, field->value), &output);
    printf("%s\n", output.text);
    return 1;
}

int main(void) {
    Registry registry = {0};
    Journal journal = {0};
    OperationEngine engine = {&registry, &journal};
    char raw[4096];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexedLine line;
        ErrCode err = {NULL};
        StatusCode status = lex_line(raw, &line, &err);
        Quest quest;
        Line output;
        size_t count;
        char metric[16];
        Quest selected[100];
        if (status != ST_OK) {
            report_error(&err);
            continue;
        }
        if (line.blank) {
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            if (line.field_count != 0) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        if (strcmp(line.command, "REGISTER") == 0) {
            status = ops_register(&engine, &line, &quest, &err);
            if (status != ST_OK) {
                report_error(&err);
                continue;
            }
            met_render_register(&quest, jrn_history_size(&journal, quest.id), &output);
            printf("%s\n", output.text);
        } else if (strcmp(line.command, "UPDATE") == 0) {
            status = ops_update(&engine, &line, &quest, &err);
            if (status != ST_OK) {
                report_error(&err);
                continue;
            }
            met_render_update(&quest, jrn_history_size(&journal, quest.id), &output);
            printf("%s\n", output.text);
        } else if (strcmp(line.command, "ROLLBACK") == 0) {
            int64_t steps = 0;
            status = ops_rollback(&engine, &line, &quest, &steps, &err);
            if (status != ST_OK) {
                report_error(&err);
                continue;
            }
            met_render_rollback(&quest, steps, jrn_history_size(&journal, quest.id), &output);
            printf("%s\n", output.text);
        } else if (strcmp(line.command, "FILTER") == 0) {
            status = srch_filter(&registry, &line, selected, 100, &count, &err);
            if (status != ST_OK) {
                report_error(&err);
                continue;
            }
            printf("OK FILTER count=%zu\n", count);
            {
                size_t index;
                for (index = 0; index < count; ++index) {
                    met_render_match(&selected[index], &output);
                    printf("%s\n", output.text);
                }
            }
        } else if (strcmp(line.command, "LEADERBOARD") == 0) {
            MetStats stats;
            status = srch_leaderboard(&registry, &line, selected, 20, &count, metric,
                                      sizeof(metric), &err);
            if (status != ST_OK) {
                report_error(&err);
                continue;
            }
            status = met_compute(registry.items, registry.count, &stats, &err);
            if (status != ST_OK) {
                report_error(&err);
                continue;
            }
            printf("OK LEADERBOARD count=%zu metric=%s\n", count, metric);
            {
                size_t index;
                for (index = 0; index < count; ++index) {
                    met_render_rank(index + 1, &selected[index], metric, &output);
                    printf("%s\n", output.text);
                }
                met_render_stats(&stats, &output);
                printf("%s\n", output.text);
            }
        } else if (strcmp(line.command, "INSPECT") == 0) {
            if (!inspect_quest(&registry, &journal, &line, &err)) {
                report_error(&err);
            }
        } else {
            printf("ERR CMD\n");
        }
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
