#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", status_code(status));
}

static void upper_command(char *command) {
    for (char *cursor = command; *cursor != '\0'; ++cursor) {
        *cursor = (char)toupper((unsigned char)*cursor);
    }
}

static void run_filter(Registry *registry, const Fields *fields, Snippet *rows) {
    int total = 0;
    int shown = 0;
    const StatusCode status = srch_filter(registry, fields, rows, SNIPPET_CAP, &total, &shown);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    printf("FILTER total=%d shown=%d\n", total, shown);
    for (int index = 0; index < shown; ++index) {
        char line[512];
        met_format_snippet(&rows[index], line, sizeof(line));
        puts(line);
    }
}

static void run_leaderboard(Registry *registry, const Fields *fields, Snippet *rows) {
    int total = 0;
    int shown = 0;
    const StatusCode status = srch_leaderboard(registry, fields, rows, SNIPPET_CAP, &total, &shown);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    printf("LEADERBOARD total=%d shown=%d\n", total, shown);
    for (int index = 0; index < shown; ++index) {
        char line[512];
        met_format_rank(index + 1, &rows[index], line, sizeof(line));
        puts(line);
    }
}

static void run_report(Registry *registry, const Fields *fields, Snippet *rows) {
    static const char *const allowed[] = {"id", "lang"};
    StatusCode status = lex_reject_unknown(fields, allowed, 2);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    if (lex_has(fields, "id") && lex_has(fields, "lang")) {
        print_error(ST_BAD_ARG);
        return;
    }
    if (lex_has(fields, "id")) {
        int64_t id = 0;
        status = lex_must_int(fields, "id", 1, MAX_ID, &id);
        if (status != ST_OK) {
            print_error(status);
            return;
        }
        const Snippet *snippet = reg_get(registry, id);
        if (snippet == NULL) {
            print_error(ST_NOT_FOUND);
            return;
        }
        char line[512];
        met_format_snippet(snippet, line, sizeof(line));
        puts(line);
        return;
    }
    const char *lang = NULL;
    char lang_buffer[LANG_CAP];
    if (lex_has(fields, "lang")) {
        status = dom_validate_lang(lex_get(fields, "lang"), lang_buffer, sizeof(lang_buffer));
        if (status != ST_OK) {
            print_error(status);
            return;
        }
        lang = lang_buffer;
    }
    int count = 0;
    if (lang == NULL) {
        count = registry->count;
        char line[512];
        met_report(registry->items, count, NULL, line, sizeof(line));
        puts(line);
        return;
    }
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].lang, lang) == 0) {
            memcpy(&rows[count], &registry->items[index], sizeof(Snippet));
            ++count;
        }
    }
    char line[512];
    met_report(rows, count, lang, line, sizeof(line));
    puts(line);
}

static void run_operation(StatusCode status, const char *message) {
    if (status == ST_OK) {
        puts(message);
    } else {
        print_error(status);
    }
}

int main(void) {
    Registry *registry = calloc(1, sizeof(Registry));
    Journal *journal = calloc(1, sizeof(Journal));
    Snippet *rows = malloc((size_t)SNIPPET_CAP * sizeof(Snippet));
    if (registry == NULL || journal == NULL || rows == NULL) {
        free(registry);
        free(journal);
        free(rows);
        return 1;
    }
    reg_init(registry);
    jrn_init(journal);
    char raw[1024];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char *line = lex_trim(raw);
        if (*line == '\0') {
            continue;
        }
        ParsedLine parsed;
        StatusCode status = lex_parse(line, &parsed);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        upper_command(parsed.command);
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        char message[256];
        if (strcmp(parsed.command, "REGISTER") == 0) {
            status = ops_register(registry, journal, &parsed.fields, message, sizeof(message));
            run_operation(status, message);
        } else if (strcmp(parsed.command, "UPDATE") == 0) {
            status = ops_update(registry, journal, &parsed.fields, message, sizeof(message));
            run_operation(status, message);
        } else if (strcmp(parsed.command, "REMOVE") == 0) {
            status = ops_remove(registry, journal, &parsed.fields, message, sizeof(message));
            run_operation(status, message);
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            status = ops_rollback(registry, journal, &parsed.fields, message, sizeof(message));
            run_operation(status, message);
        } else if (strcmp(parsed.command, "FILTER") == 0) {
            run_filter(registry, &parsed.fields, rows);
        } else if (strcmp(parsed.command, "LEADERBOARD") == 0) {
            run_leaderboard(registry, &parsed.fields, rows);
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            run_report(registry, &parsed.fields, rows);
        } else {
            print_error(ST_BAD_CMD);
        }
    }
    free(rows);
    free(journal);
    free(registry);
    return 0;
}
