#include "common.h"

static bool valid_notebook(const char *token)
{
    return strcmp(token, "*") == 0 ||
           lex_token_ok(token, MAX_NOTEBOOK_LEN);
}

static void handle_find(Registry *registry, const LexLine *line)
{
    int64_t minimum = 0;
    int64_t limit_value = 0;
    SortMode mode;
    if (!lex_decode_int(line->token[2], &minimum) ||
        !lex_decode_int(line->token[4], &limit_value) ||
        !dom_parse_sort(line->token[3], &mode)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!valid_notebook(line->token[1])) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (minimum < 0 || minimum > 100 || limit_value < 1 || limit_value > 100) {
        printf("ERR RANGE\n");
        return;
    }
    NoteVec matches;
    NoteVec ordered;
    if (srch_filter(registry, line->token[1], (int)minimum, &matches) != ST_OK) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (srch_rank(&matches, matches.count, &ordered) != ST_OK) {
        printf("ERR BAD_ARG\n");
        srch_vec_free(&matches);
        return;
    }
    srch_vec_free(&matches);
    srch_sort(&ordered, mode);
    if (ordered.count > (size_t)limit_value) {
        ordered.count = (size_t)limit_value;
    }
    if (ordered.count == 0) {
        printf("NONE\n");
        srch_vec_free(&ordered);
        return;
    }
    char text[LINE_CAP];
    for (size_t i = 0; i < ordered.count; ++i) {
        met_format_list_note(&ordered.items[i], text, sizeof(text));
        printf("%s\n", text);
    }
    printf("COUNT n=%zu\n", ordered.count);
    srch_vec_free(&ordered);
}

static void handle_report(Registry *registry, const LexLine *line)
{
    int64_t limit_value = 0;
    if (!lex_decode_int(line->token[2], &limit_value)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!valid_notebook(line->token[1])) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (limit_value < 1 || limit_value > 100) {
        printf("ERR RANGE\n");
        return;
    }
    NoteVec matches;
    NoteVec shown;
    if (srch_filter(registry, line->token[1], 0, &matches) != ST_OK) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (srch_rank(&matches, (size_t)limit_value, &shown) != ST_OK) {
        printf("ERR BAD_ARG\n");
        srch_vec_free(&matches);
        return;
    }
    met_print_report(&matches, &shown, stdout);
    srch_vec_free(&shown);
    srch_vec_free(&matches);
}

static void dispatch(Registry *registry, Journal *journal, const char *command,
                     const LexLine *line)
{
    Ops ops = {registry, journal};
    char out[LINE_CAP];
    if (strcmp(command, "ADD") == 0) {
        ops_add(&ops, line, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "EDIT") == 0) {
        ops_edit(&ops, line, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "DELETE") == 0) {
        ops_delete(&ops, line, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "UNDO") == 0) {
        ops_undo(&ops, line, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "SHOW") == 0) {
        int64_t id = 0;
        if (!lex_decode_int(line->token[1], &id)) {
            printf("ERR BAD_ARG\n");
            return;
        }
        const Note *note = reg_get(registry, id);
        if (note == NULL) {
            printf("ERR NOT_FOUND\n");
            return;
        }
        met_format_note(note, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "FIND") == 0) {
        handle_find(registry, line);
    } else if (strcmp(command, "REPORT") == 0) {
        handle_report(registry, line);
    } else {
        printf("ERR BAD_ARG\n");
    }
}

int main(void)
{
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char raw[4096];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        if (lex_tokenize(raw, &line) != ST_OK) {
            printf("ERR BAD_ARG\n");
            continue;
        }
        if (line.count == 0) {
            continue;
        }
        if (lex_is_stop(line.token[0])) {
            if (line.count != 1) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            break;
        }
        char command[16];
        if (lex_validate(&line, command) != ST_OK) {
            printf("ERR BAD_ARG\n");
            continue;
        }
        dispatch(&registry, &journal, command, &line);
    }
    jrn_destroy(&journal);
    reg_destroy(&registry);
    return 0;
}
