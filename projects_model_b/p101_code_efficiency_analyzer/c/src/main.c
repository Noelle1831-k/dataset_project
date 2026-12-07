#include "common.h"

static bool main_blank(const char *raw)
{
    for (const char *p = raw; *p != '\0'; p++) {
        if (!isspace((unsigned char)*p)) {
            return false;
        }
    }
    return true;
}

static void main_flush(const StrList *lines)
{
    for (size_t i = 0; i < lines->size; i++) {
        fputs(lines->items[i], stdout);
        fputc('\n', stdout);
    }
}

static const char *main_filter(const Fields *fields, Registry *reg, StrList *lines)
{
    FilterSpec spec;
    const char *err = srch_read_spec(fields, &spec);
    if (err != NULL) {
        return err;
    }
    RecordList all;
    RecordList kept;
    reg_records(reg, &all);
    srch_select(&all, &spec, &kept);
    met_filter_header(lines, kept.size);
    for (size_t i = 0; i < kept.size; i++) {
        met_row(lines, &kept.items[i]);
    }
    rl_free(&all);
    rl_free(&kept);
    return NULL;
}

static const char *main_board(const Fields *fields, Registry *reg, StrList *lines)
{
    BoardArgs args;
    const char *err = srch_read_board_args(fields, &args);
    if (err != NULL) {
        return err;
    }
    RecordList all;
    RecordList ranked;
    reg_records(reg, &all);
    srch_leaderboard(&all, args.metric_index, args.top, &ranked);
    met_board_header(lines, ranked.size, args.metric_index);
    int position = 0;
    while (position < (int)ranked.size) {
        const Record *record = &ranked.items[position];
        met_rank(lines, position + 1, record, args.metric_index,
                 srch_metric_value(record, args.metric_index));
        position++;
    }
    rl_free(&all);
    rl_free(&ranked);
    return NULL;
}

static const char *main_report(const Fields *fields, Registry *reg, StrList *lines)
{
    static const char *const allowed[1] = {"id"};
    const char *err = lex_reject_extra(fields, allowed, 1);
    const char *raw = NULL;
    int64_t rid = 0;
    if (err != NULL) {
        return err;
    }
    if ((err = lex_require(fields, "id", &raw)) != NULL) {
        return err;
    }
    if ((err = lex_decode_int(raw, 1, 99999, &rid)) != NULL) {
        return err;
    }
    const Record *record = reg_get(reg, rid);
    if (record == NULL) {
        return "NOT_FOUND";
    }
    met_report(lines, record);
    return NULL;
}

static const char *main_inspect(const Fields *fields, Registry *reg, Journal *journal,
                                StrList *lines)
{
    if (fields->count != 0) {
        return "BAD_ARG";
    }
    RecordList all;
    reg_records(reg, &all);
    met_inspect(lines, &all, reg, journal);
    rl_free(&all);
    return NULL;
}

static const char *main_dispatch(const char *verb, const Fields *fields, Registry *reg,
                                 Journal *journal, StrList *lines)
{
    if (strcmp(verb, "REGISTER") == 0) {
        return ops_register(reg, journal, fields, lines);
    }
    if (strcmp(verb, "UPDATE") == 0) {
        return ops_update(reg, journal, fields, lines);
    }
    if (strcmp(verb, "REMOVE") == 0) {
        return ops_remove(reg, journal, fields, lines);
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, fields, lines);
    }
    if (strcmp(verb, "FILTER") == 0) {
        return main_filter(fields, reg, lines);
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        return main_board(fields, reg, lines);
    }
    if (strcmp(verb, "REPORT") == 0) {
        return main_report(fields, reg, lines);
    }
    if (strcmp(verb, "INSPECT") == 0) {
        return main_inspect(fields, reg, journal, lines);
    }
    return "UNKNOWN";
}

int main(void)
{
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char raw[1024];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        if (main_blank(raw)) {
            continue;
        }
        Line line;
        Fields fields;
        StrList lines;
        out_init(&lines);
        const char *err = lex_parse_line(raw, &line);
        if (err == NULL && strcmp(line.verb, "EXIT") == 0) {
            out_free(&lines);
            break;
        }
        if (err == NULL && strcmp(line.verb, "QUIT") == 0) {
            out_free(&lines);
            break;
        }
        if (err == NULL) {
            err = lex_parse_fields(&line, &fields);
        }
        if (err == NULL) {
            err = main_dispatch(line.verb, &fields, &registry, &journal, &lines);
        }
        if (err != NULL) {
            printf("ERR %s\n", err);
        } else {
            main_flush(&lines);
        }
        out_free(&lines);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
