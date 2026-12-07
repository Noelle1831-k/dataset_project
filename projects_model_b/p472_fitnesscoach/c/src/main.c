#include "common.h"

static void print_lines(const Lines *out) {
    for (int i = 0; i < out->count; ++i) {
        fputs(out->items[i], stdout);
        fputc('\n', stdout);
    }
}

static void print_error(StatusCode code) {
    printf("ERR %s\n", st_code(code));
}

int main(void) {
    static Engine eng;
    char buffer[2048];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        Line line;
        Lines out;
        StatusCode st = lex_line(buffer, &line);
        if (st != ST_OK) {
            print_error(st);
            continue;
        }
        if (line.command[0] == '\0') continue;
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) return 0;
        out_reset(&out);
        if (strcmp(line.command, "REGISTER") == 0) {
            st = ops_register(&eng, &line, &out);
        } else if (strcmp(line.command, "ADDEX") == 0) {
            st = ops_addex(&eng, &line, &out);
        } else if (strcmp(line.command, "REMOVEEX") == 0) {
            st = ops_removeex(&eng, &line, &out);
        } else if (strcmp(line.command, "PLAN") == 0) {
            st = ops_plan(&eng, &line, &out);
        } else if (strcmp(line.command, "LOG") == 0) {
            st = ops_log(&eng, &line, &out);
        } else if (strcmp(line.command, "ROLLBACK") == 0) {
            st = ops_rollback(&eng, &line, &out);
        } else if (strcmp(line.command, "SEARCH") == 0) {
            st = srch_render(&eng.reg, &line, &out);
        } else if (strcmp(line.command, "BOARD") == 0) {
            st = srch_board(&eng.reg, &line, &out);
        } else if (strcmp(line.command, "REPORT") == 0) {
            char id[16];
            st = lex_require(&line, "id", NULL);
            if (st == ST_OK) st = lex_id(&line, "id", id, sizeof(id));
            if (st == ST_OK) {
                Client *client = reg_find_client(&eng.reg, id);
                st = client == NULL ? ST_NOT_FOUND : met_render(client, &out);
            }
        } else {
            st = ST_UNKNOWN_CMD;
        }
        if (st != ST_OK) {
            print_error(st);
        } else {
            print_lines(&out);
        }
    }
    return 0;
}
