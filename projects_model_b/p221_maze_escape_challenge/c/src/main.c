#include "common.h"

static StatusCode parse_run_id(const char *text, int *run_id) {
    int64_t value;
    StatusCode code = lex_parse_int(text, 1, 100000000, &value);
    if (code == ST_OK) {
        *run_id = (int)value;
    }
    return code;
}

static bool line_blank(const char *line) {
    size_t index;
    for (index = 0; line[index] != '\0'; ++index) {
        if (!isspace((unsigned char)line[index])) {
            return false;
        }
    }
    return true;
}

static StatusCode dispatch(const Parsed *parsed, Registry *registry, Journal *journal,
                           char *out, size_t cap) {
    static const char *const LEVEL_KEYS[] = {"level", "budget"};
    static const char *const MOVE_KEYS[] = {"run", "dir"};
    static const char *const UNDO_KEYS[] = {"run", "count"};
    static const char *const SCORE_KEYS[] = {"run", "cell"};
    char direction;
    int run_id;
    int64_t number;
    StatusCode code;
    if (strcmp(parsed->command, "INIT") == 0) {
        code = lex_require_keys(parsed, LEVEL_KEYS, 2, NULL, 0);
        if (code != ST_OK) {
            return code;
        }
        code = lex_parse_int(lex_field(parsed, "level"), 1, 20, &number);
        if (code != ST_OK) {
            return code;
        }
        {
            int64_t budget;
            code = lex_parse_int(lex_field(parsed, "budget"), 40, 2000, &budget);
            if (code != ST_OK) {
                return code;
            }
            return ops_init(registry, journal, (int)number, (int)budget, out, cap);
        }
    }
    if (strcmp(parsed->command, "MOVE") == 0) {
        code = lex_require_keys(parsed, MOVE_KEYS, 2, NULL, 0);
        if (code != ST_OK) {
            return code;
        }
        code = parse_run_id(lex_field(parsed, "run"), &run_id);
        if (code != ST_OK) {
            return code;
        }
        code = lex_direction(lex_field(parsed, "dir"), &direction);
        if (code != ST_OK) {
            return code;
        }
        return ops_move(registry, journal, run_id, &direction, out, cap);
    }
    if (strcmp(parsed->command, "UNDO") == 0) {
        code = lex_require_keys(parsed, UNDO_KEYS, 2, NULL, 0);
        if (code != ST_OK) {
            return code;
        }
        code = parse_run_id(lex_field(parsed, "run"), &run_id);
        if (code != ST_OK) {
            return code;
        }
        code = lex_parse_int(lex_field(parsed, "count"), 1, 100, &number);
        if (code != ST_OK) {
            return code;
        }
        return ops_undo(registry, journal, run_id, (int)number, out, cap);
    }
    if (strcmp(parsed->command, "INSPECT") == 0) {
        static const char *const OPTIONAL_CELL[] = {"cell"};
        int row = 0;
        int col = 0;
        bool has_cell;
        Run *run;
        code = lex_require_keys(parsed, SCORE_KEYS, 1, OPTIONAL_CELL, 1);
        if (code != ST_OK) {
            return code;
        }
        code = parse_run_id(lex_field(parsed, "run"), &run_id);
        if (code != ST_OK) {
            return code;
        }
        has_cell = lex_has_key(parsed, "cell");
        if (has_cell) {
            run = reg_find(registry, run_id);
            if (run == NULL) {
                return ST_NOT_FOUND;
            }
            code = lex_parse_cell(lex_field(parsed, "cell"), run->height, run->width, &row, &col);
            if (code != ST_OK) {
                return code;
            }
        }
        return ops_inspect(registry, run_id, row, col, has_cell, out, cap);
    }
    if (strcmp(parsed->command, "SCORE") == 0) {
        code = lex_require_keys(parsed, SCORE_KEYS, 1, NULL, 0);
        if (code != ST_OK) {
            return code;
        }
        code = parse_run_id(lex_field(parsed, "run"), &run_id);
        if (code != ST_OK) {
            return code;
        }
        return ops_score(registry, run_id, out, cap);
    }
    if (strcmp(parsed->command, "STATS") == 0) {
        code = lex_require_keys(parsed, NULL, 0, NULL, 0);
        if (code != ST_OK) {
            return code;
        }
        return ops_stats(registry, out, cap);
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry registry;
    Journal journal;
    Parsed parsed;
    StatusCode code;
    char line[LINE_CAP];
    char output[LINE_CAP];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (line_blank(line)) {
            continue;
        }
        if (!lex_parse_line(line, &parsed, &code)) {
            printf("ERR %s\n", status_message(code));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0) {
            code = lex_require_keys(&parsed, NULL, 0, NULL, 0);
            if (code != ST_OK) {
                printf("ERR %s\n", status_message(code));
                continue;
            }
            printf("BYE\n");
            return 0;
        }
        code = dispatch(&parsed, &registry, &journal, output, sizeof(output));
        if (code == ST_OK) {
            printf("%s\n", output);
        } else {
            printf("ERR %s\n", status_message(code));
        }
    }
    return 0;
}
