#include "common.h"

static const char *const REPORT_KEYS[] = {"id", "sort", "order", "top", "body"};

static bool blank_line(const char *line) {
    for (const char *cursor = line; *cursor != '\0'; ++cursor) {
        if (!isspace((unsigned char)*cursor)) return false;
    }
    return true;
}

static StatusCode handle_report(Engine *engine, const Parsed *parsed, Output *output) {
    StatusCode status = lex_allow_only(parsed, REPORT_KEYS, 5);
    const char *sort_name = "SCIENCE";
    const char *order_name = "DESC";
    const char *body = NULL;
    i64 top_value = 3;
    if (status == ST_OK && lex_option(parsed, "sort") != NULL) {
        status = lex_enum(parsed, "sort", (const char *const[]){
            "SCIENCE", "FUEL", "HULL", "ID"}, 4, 7, &sort_name);
    }
    if (status == ST_OK && lex_option(parsed, "order") != NULL) {
        status = lex_enum(parsed, "order", (const char *const[]){"ASC", "DESC"}, 2, 4, &order_name);
    }
    if (status == ST_OK) status = lex_int(parsed, "top", 1, 50, 3, true, &top_value);
    if (status == ST_OK && lex_option(parsed, "body") != NULL) {
        status = lex_enum(parsed, "body", BODY_NAMES, BODY_COUNT, 10, &body);
    }
    if (status != ST_OK) return status;
    if (lex_option(parsed, "id") != NULL) {
        char mid[9];
        status = lex_mission_id(parsed, mid);
        if (status != ST_OK) return status;
        const Mission *mission = reg_find_const(engine->reg, mid);
        if (mission == NULL) return ST_NOT_FOUND;
        met_add_mission(output, mission);
        return ST_OK;
    }
    const size_t total = reg_count(engine->reg);
    Mission *selected = NULL;
    Mission *ranked = NULL;
    if (total > 0) {
        selected = (Mission *)malloc(total * sizeof(Mission));
        ranked = (Mission *)malloc(total * sizeof(Mission));
        if (selected == NULL || ranked == NULL) {
            free(selected);
            free(ranked);
            return ST_STATE;
        }
    }
    const size_t filtered = srch_filter(engine->reg->items, total, body, selected, total);
    Summary summary;
    met_summarize(selected, filtered, &summary);
    met_add_summary(output, &summary);
    SortKey key = SORT_SCIENCE;
    if (strcmp(sort_name, "FUEL") == 0) key = SORT_FUEL;
    if (strcmp(sort_name, "HULL") == 0) key = SORT_HULL;
    if (strcmp(sort_name, "ID") == 0) key = SORT_ID;
    const size_t ranked_count = srch_rank(selected, filtered, key, strcmp(order_name, "DESC") == 0,
                                          (size_t)top_value, ranked, total);
    for (size_t index = 0; index < ranked_count; ++index) met_add_rank(output, index + 1, &ranked[index]);
    free(selected);
    free(ranked);
    return ST_OK;
}

static StatusCode dispatch(Engine *engine, const Parsed *parsed, Output *output) {
    if (strcmp(parsed->command, "INIT") == 0) return ops_init(engine, parsed, output);
    if (strcmp(parsed->command, "MOVE") == 0) return ops_move(engine, parsed, output);
    if (strcmp(parsed->command, "SCAN") == 0) return ops_scan(engine, parsed, output);
    if (strcmp(parsed->command, "UPGRADE") == 0) return ops_upgrade(engine, parsed, output);
    if (strcmp(parsed->command, "REPORT") == 0) return handle_report(engine, parsed, output);
    if (strcmp(parsed->command, "ROLLBACK") == 0) return ops_rollback(engine, parsed, output);
    return ST_SYNTAX;
}

int main(void) {
    Registry registry;
    Journal journal;
    Engine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.reg = &registry;
    engine.jrn = &journal;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        const size_t length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') line[length - 1] = '\0';
        if (length > 1 && line[length - 2] == '\r') line[length - 2] = '\0';
        if (blank_line(line)) continue;
        Parsed parsed;
        Output output;
        output.count = 0;
        StatusCode status = lex_tokenize(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
            continue;
        }
        if (parsed.command[0] == '\0') continue;
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (lex_allow_only(&parsed, (const char *const[]){NULL}, 0) != ST_OK) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        status = dispatch(&engine, &parsed, &output);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
        } else {
            out_print(&output);
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
