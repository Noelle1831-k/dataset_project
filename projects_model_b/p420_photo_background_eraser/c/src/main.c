#include "common.h"

char g_error[ERR_LEN];
void err_set(const char *code) { snprintf(g_error, sizeof(g_error), "%s", code); }
void err_clear(void) { g_error[0] = '\0'; }

static bool main_blank(const char *line)
{
    return strspn(line, " \t\r\n") == strlen(line);
}

static void main_lower(char *text)
{
    for (size_t index = 0; text[index] != '\0'; index++) {
        text[index] = (char)tolower((unsigned char)text[index]);
    }
}

static bool main_values(const ParsedLine *parsed, const char *keys[], int count,
                        const char *values[])
{
    return lex_exact(parsed, keys, count, values) == ST_OK;
}

static bool main_command(Registry *registry, const ParsedLine *parsed, bool *stop)
{
    const char *command = parsed->command;
    char out[512], id[ID_LEN];
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (parsed->arg_count != 0) { err_set("BAD_ARG"); return false; }
        *stop = true;
        return true;
    }
    if (strcmp(command, "CREATE") == 0) {
        const char *keys[] = {"id", "w", "h", "bg"}, *values[4];
        int64_t width, height;
        int bg;
        if (!main_values(parsed, keys, 4, values) || lex_decode_id(values[0], id) != ST_OK ||
            lex_decode_int(values[1], 1, INT_MAX, &width) != ST_OK ||
            lex_decode_int(values[2], 1, INT_MAX, &height) != ST_OK ||
            lex_decode_color(values[3], &bg) != ST_OK) return false;
        Image *image = ops_create(registry, id, (int)width, (int)height, bg);
        if (image == NULL) return false;
        met_create_line(image, out, sizeof(out));
        printf("%s\n", out);
        return true;
    }
    if (strcmp(command, "ERASE") == 0 || strcmp(command, "RESTORE") == 0) {
        const char *keys[] = {"id", "x", "y", "w", "h"}, *values[5];
        int64_t numbers[4];
        for (int index = 0; index < 4; index++) {
            if (!main_values(parsed, keys, 5, values)) return false;
            if (lex_decode_int(values[index + 1], index < 2 ? 0 : 1,
                               INT_MAX, &numbers[index]) != ST_OK) return false;
        }
        int changed;
        bool erase = strcmp(command, "ERASE") == 0;
        if (lex_decode_id(values[0], id) != ST_OK) return false;
        Image *image = erase
            ? ops_erase(registry, id, (int)numbers[0], (int)numbers[1],
                        (int)numbers[2], (int)numbers[3], &changed)
            : ops_restore(registry, id, (int)numbers[0], (int)numbers[1],
                          (int)numbers[2], (int)numbers[3], &changed);
        if (image == NULL) return false;
        if (erase) met_erase_line(image, changed, out, sizeof(out));
        else met_restore_line(image, changed, out, sizeof(out));
        printf("%s\n", out);
        return true;
    }
    if (strcmp(command, "REPLACE") == 0) {
        const char *keys[] = {"id", "bg"}, *values[2];
        int bg;
        if (!main_values(parsed, keys, 2, values) || lex_decode_id(values[0], id) != ST_OK ||
            lex_decode_color(values[1], &bg) != ST_OK) return false;
        Image *image = ops_replace(registry, id, bg);
        if (image == NULL) return false;
        met_replace_line(image, out, sizeof(out));
        printf("%s\n", out);
        return true;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        const char *keys[] = {"id", "steps"}, *values[2];
        int64_t steps;
        int old_revision;
        if (!main_values(parsed, keys, 2, values) || lex_decode_id(values[0], id) != ST_OK ||
            lex_decode_int(values[1], 1, INT_MAX, &steps) != ST_OK) return false;
        Image *image = ops_rollback(registry, id, (int)steps, &old_revision);
        if (image == NULL) return false;
        met_rollback_line(image, (int)steps, old_revision, out, sizeof(out));
        printf("%s\n", out);
        return true;
    }
    if (strcmp(command, "INSPECT") == 0) {
        const char *keys[] = {"id"}, *values[1];
        if (!main_values(parsed, keys, 1, values) || lex_decode_id(values[0], id) != ST_OK)
            return false;
        Image *image = ops_lookup(registry, id);
        if (image == NULL) return false;
        met_inspect_line(image, out, sizeof(out));
        printf("%s\n", out);
        return true;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        int metric_index = lex_find_arg(parsed, "metric");
        int state_index = lex_find_arg(parsed, "state");
        int top_index = lex_find_arg(parsed, "top");
        char metric[VAL_LEN] = "coverage", state[VAL_LEN] = "all";
        int64_t top = 5;
        for (int index = 0; index < parsed->arg_count; index++) {
            const char *key = parsed->args[index].key;
            if (strcmp(key, "metric") != 0 && strcmp(key, "top") != 0 &&
                strcmp(key, "state") != 0) { err_set("BAD_ARG"); return false; }
        }
        if (metric_index >= 0) snprintf(metric, sizeof(metric), "%s",
                                       parsed->args[metric_index].value);
        if (state_index >= 0) snprintf(state, sizeof(state), "%s",
                                      parsed->args[state_index].value);
        if (top_index >= 0 && lex_decode_int(parsed->args[top_index].value, 1, 100, &top) != ST_OK)
            return false;
        main_lower(metric);
        main_lower(state);
        if ((strcmp(metric, "coverage") && strcmp(metric, "erased") && strcmp(metric, "id")) ||
            (strcmp(state, "all") && strcmp(state, "untouched") &&
             strcmp(state, "editing") && strcmp(state, "ready"))) {
            err_set("BAD_ARG");
            return false;
        }
        Board board;
        if (srch_leaderboard(registry, state, metric, (int)top, &board) != ST_OK) return false;
        met_header(board.matched, board.row_count, out, sizeof(out));
        printf("%s\n", out);
        for (size_t index = 0; index < board.row_count; index++) {
            met_row((int)(index + 1), board.rows[index], out, sizeof(out));
            printf("%s\n", out);
        }
        srch_free(&board);
        return true;
    }
    err_set("UNKNOWN_COMMAND");
    return false;
}

int main(void)
{
    Registry registry;
    char line[2048];
    reg_init(&registry);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (main_blank(line)) continue;
        err_clear();
        ParsedLine parsed;
        if (lex_parse_line(line, &parsed) != ST_OK) {
            printf("ERR %s\n", g_error);
            continue;
        }
        bool stop = false;
        if (!main_command(&registry, &parsed, &stop)) {
            printf("ERR %s\n", g_error);
            continue;
        }
        if (stop) break;
    }
    reg_free(&registry);
    return 0;
}
