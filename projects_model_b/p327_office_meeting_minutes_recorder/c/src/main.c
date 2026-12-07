#include "common.h"

static OperationEngine engine;
static RankBoard board;
static Record selected[MAX_RECORDS];

static bool main_blank(const char *line)
{
    while (*line != '\0') {
        if (!isspace((unsigned char)*line)) {
            return false;
        }
        ++line;
    }
    return true;
}

static bool main_exit_command(const char *line)
{
    char command[8];
    size_t length = 0;
    while (*line != '\0' && isspace((unsigned char)*line)) {
        ++line;
    }
    while (*line != '\0' && !isspace((unsigned char)*line)) {
        if (length + 1 >= sizeof(command)) {
            return false;
        }
        command[length] = (char)toupper((unsigned char)*line);
        length += 1;
        ++line;
    }
    command[length] = '\0';
    return strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0;
}

static void main_error(StatusCode status)
{
    printf("ERR %s\n", st_text(status));
}

int main(void)
{
    char line[4096];
    reg_init(&engine.registry);
    jrn_init(&engine.journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        StatusCode status;
        char command[MAX_COMMAND_LEN];
        Args args;
        char output[MAX_LINE_OUT];
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
            }
            main_error(ST_SYNTAX);
            continue;
        }
        if (main_blank(line)) {
            continue;
        }
        if (main_exit_command(line)) {
            return 0;
        }
        status = lex_decode(line, command, &args);
        if (status != ST_OK) {
            main_error(status);
            continue;
        }
        if (strcmp(command, "REGISTER") == 0) {
            status = ops_register(&engine, &args, output, sizeof(output));
        } else if (strcmp(command, "UPDATE") == 0) {
            status = ops_update(&engine, &args, output, sizeof(output));
        } else if (strcmp(command, "REMOVE") == 0) {
            status = ops_remove(&engine, &args, output, sizeof(output));
        } else if (strcmp(command, "ROLLBACK") == 0) {
            status = ops_rollback(&engine, &args, output, sizeof(output));
        } else if (strcmp(command, "INSPECT") == 0) {
            status = ops_inspect(&engine, &args, output, sizeof(output));
        } else if (strcmp(command, "FILTER") == 0) {
            int count = 0;
            status = srch_filter(&engine.registry, &args, selected, &count);
            if (status == ST_OK) {
                printf("OK FILTER count=%d\n", count);
                for (int index = 0; index < count; ++index) {
                    dom_format_row(&selected[index], output, sizeof(output));
                    printf("%s\n", output);
                }
            }
            if (status != ST_OK) {
                main_error(status);
            }
            continue;
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            status = srch_leaderboard(&engine.registry, &args, &board);
            if (status == ST_OK) {
                printf("OK LEADERBOARD metric=%s count=%d\n", board.metric, board.count);
                for (int index = 0; index < board.count; ++index) {
                    printf("RANK rank=%d id=%s value=%" PRId64 "\n", index + 1,
                           board.rows[index].record.id, board.rows[index].value);
                }
            }
            if (status != ST_OK) {
                main_error(status);
            }
            continue;
        } else if (strcmp(command, "REPORT") == 0) {
            int count = 0;
            int line_count = 0;
            char lines[2][MAX_LINE_OUT];
            status = srch_filter(&engine.registry, &args, selected, &count);
            if (status == ST_OK) {
                met_render_report(selected, count, lines, &line_count);
                for (int index = 0; index < line_count; ++index) {
                    printf("%s\n", lines[index]);
                }
            }
            if (status != ST_OK) {
                main_error(status);
            }
            continue;
        } else {
            main_error(ST_SYNTAX);
            continue;
        }
        if (status != ST_OK) {
            main_error(status);
        } else {
            printf("%s\n", output);
        }
    }
    return 0;
}
