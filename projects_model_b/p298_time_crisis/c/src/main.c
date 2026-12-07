#include "common.h"

static void print_buffer(const LineBuffer *buffer) {
    for (int index = 0; index < buffer->count; index++) {
        printf("%s\n", buffer->lines[index]);
    }
}

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_text(status));
}

static bool is_exit(const Command *command) {
    return strcmp(command->verb, "EXIT") == 0 || strcmp(command->verb, "QUIT") == 0;
}

int run(void) {
    Registry registry;
    Journal journal;
    Ops ops;
    reg_init(&registry);
    StatusCode status = jrn_init(&journal, MAX_JOURNAL);
    if (status != ST_OK) {
        print_error(status);
        return 0;
    }
    ops.reg = &registry;
    ops.journal = &journal;
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        if (length == sizeof(line) - 1 && line[length - 1] != '\n' && !feof(stdin)) {
            int ch;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
                /* discard an overlong protocol line */
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        Command command;
        bool is_blank = false;
        status = lex_parse_line(line, &command, &is_blank);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (is_blank) continue;
        if (is_exit(&command)) {
            if (command.argc != 0) {
                print_error(ST_SYNTAX);
                continue;
            }
            break;
        }
        char out[OUT_LINE_CAP];
        LineBuffer buffer;
        linebuf_init(&buffer);
        if (strcmp(command.verb, "INIT") == 0) {
            status = ops_init_agent(&ops, &command, out, sizeof(out));
            if (status == ST_OK) printf("%s\n", out);
            else print_error(status);
        } else if (strcmp(command.verb, "ENGAGE") == 0) {
            status = ops_engage(&ops, &command, out, sizeof(out));
            if (status == ST_OK) printf("%s\n", out);
            else print_error(status);
        } else if (strcmp(command.verb, "RESUPPLY") == 0) {
            status = ops_resupply(&ops, &command, out, sizeof(out));
            if (status == ST_OK) printf("%s\n", out);
            else print_error(status);
        } else if (strcmp(command.verb, "ROLLBACK") == 0) {
            static const char *const allowed[] = {"steps"};
            static const char *const required[] = {"steps"};
            int64_t steps = 0;
            status = lex_check_keys(&command, allowed, 1, required, 1);
            if (status == ST_OK) status = lex_read_int(&command, "steps", 1, 1000, &steps);
            int history = 0;
            if (status == ST_OK) status = jrn_rollback(&journal, &registry, steps, &history);
            if (status == ST_OK) {
                printf("OK ROLLBACK steps=%" PRId64 " restored=%d history=%d\n",
                       steps, reg_count(&registry), history);
            } else {
                print_error(status);
            }
        } else if (strcmp(command.verb, "FILTER") == 0) {
            status = srch_filter(&registry, &command, &buffer);
            if (status == ST_OK) print_buffer(&buffer);
            else print_error(status);
        } else if (strcmp(command.verb, "LEADERBOARD") == 0) {
            status = met_leaderboard(&registry, &command, &buffer);
            if (status == ST_OK) print_buffer(&buffer);
            else print_error(status);
        } else if (strcmp(command.verb, "REPORT") == 0) {
            status = met_report(&registry, &command, &buffer);
            if (status == ST_OK) print_buffer(&buffer);
            else print_error(status);
        } else {
            print_error(ST_UNKNOWN);
        }
    }
    jrn_free(&journal);
    return 0;
}

int main(void) {
    return run();
}
