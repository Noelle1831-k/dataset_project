#include "common.h"

void lines_reset(Lines *lines) {
    lines->count = 0;
}

void lines_add(Lines *lines, const char *format, ...) {
    va_list arguments;
    if (lines->count >= MAX_LINES) {
        return;
    }
    va_start(arguments, format);
    vsnprintf(lines->text[lines->count], LINE_CAP, format, arguments);
    va_end(arguments);
    lines->count++;
}

static StatusCode show_state(Registry *registry, const Args *args, Lines *lines) {
    static const char *const allowed[] = {"run"};
    bool has_run = false;
    int64_t id = 0;
    Run *run;
    StatusCode status = lex_ensure_keys(args, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "run", false, 0, 1, INT64_MAX, &id, &has_run);
    if (status != ST_OK) {
        return status;
    }
    if (!has_run) {
        run = reg_active(registry);
        if (run == NULL) {
            return ST_NO_ACTIVE;
        }
    } else {
        run = reg_get(registry, id);
        if (run == NULL) {
            return ST_NOT_FOUND;
        }
    }
    met_render_state(run, lines);
    return ST_OK;
}

int main(void) {
    Registry registry;
    Journal journal;
    char raw[2048];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char command[32];
        Args args;
        Lines lines;
        StatusCode status;
        bool stop = false;
        int parsed;
        lines_reset(&lines);
        parsed = lex_line(raw, command, &args, &status);
        if (!parsed) {
            if (status != ST_OK) {
                printf("ERR %s\n", st_code(status));
            }
            continue;
        }
        if (strcmp(command, "INIT") == 0) {
            status = ops_init(&registry, &journal, &args, &lines);
        } else if (strcmp(command, "PLACE") == 0) {
            status = ops_place(&registry, &journal, &args, &lines);
        } else if (strcmp(command, "UNDO") == 0) {
            status = ops_undo(&registry, &journal, &args, &lines);
        } else if (strcmp(command, "STATE") == 0) {
            status = show_state(&registry, &args, &lines);
        } else if (strcmp(command, "QUERY") == 0) {
            status = srch_query(&registry, &args, &lines);
        } else if (strcmp(command, "STATS") == 0) {
            status = met_stats(&registry, &args, &lines);
        } else if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            static const char *const no_keys[] = {""};
            status = lex_ensure_keys(&args, no_keys, 0);
            stop = status == ST_OK;
        } else {
            status = ST_UNKNOWN_COMMAND;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
        } else {
            int index;
            for (index = 0; index < lines.count; index++) {
                printf("%s\n", lines.text[index]);
            }
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
