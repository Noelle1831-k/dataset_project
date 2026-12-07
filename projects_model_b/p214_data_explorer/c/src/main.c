#include "common.h"

typedef struct {
    const char *name;
    int code;
} Route;

static const Route ROUTES[] = {
    {"REGISTER", 1},
    {"APPEND", 2},
    {"UPDATE", 3},
    {"REMOVE", 4},
    {"ROLLBACK", 5},
    {"FILTER", 6},
    {"REPORT", 7},
};

static int route_code(const char *command) {
    int count = (int)(sizeof(ROUTES) / sizeof(ROUTES[0]));
    for (int i = 0; i < count; i += 1) {
        if (strcmp(ROUTES[i].name, command) == 0) {
            return ROUTES[i].code;
        }
    }
    return 0;
}

static void handle_filter(Registry *registry, char **args, int argc) {
    if (argc != 3 && argc != 4) {
        printf("ERR ARGS\n");
        return;
    }
    const char *dataset_id = args[0];
    const char *op = args[1];
    int64_t threshold = 0;
    const char *tag = argc == 4 ? args[3] : NULL;
    if (!lex_valid_id(dataset_id, MAX_ID)) {
        printf("ERR ID\n");
        return;
    }
    if (!dom_is_filter_op(op)) {
        printf("ERR OP\n");
        return;
    }
    if (!lex_parse_int(args[2], &threshold)) {
        printf("ERR NUMBER\n");
        return;
    }
    if (tag != NULL && !lex_valid_id(tag, MAX_ID)) {
        printf("ERR TAG\n");
        return;
    }
    Dataset *dataset = reg_get(registry, dataset_id);
    if (dataset == NULL) {
        printf("ERR NO_DATASET\n");
        return;
    }
    Observation matches[MAX_ROWS];
    int count = srch_filter(dataset, op, threshold, tag, matches);
    met_print_filter(matches, count);
}

static void handle_report(Registry *registry, char **args, int argc) {
    if (argc != 1) {
        printf("ERR ARGS\n");
        return;
    }
    const char *dataset_id = args[0];
    if (!lex_valid_id(dataset_id, MAX_ID)) {
        printf("ERR ID\n");
        return;
    }
    Dataset *dataset = reg_get(registry, dataset_id);
    if (dataset == NULL) {
        printf("ERR NO_DATASET\n");
        return;
    }
    Stats stats;
    met_summarize(dataset, &stats);
    met_print_report(dataset_id, &stats);
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int token_count = lex_split(line, tokens, MAX_TOKENS);
        if (token_count == 0) {
            continue;
        }
        const char *command = tokens[0];
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (token_count != 1) {
                printf("ERR ARGS\n");
                continue;
            }
            break;
        }
        int code = route_code(command);
        char **args = tokens + 1;
        int argc = token_count - 1;
        Output out;
        out_reset(&out);
        StatusCode status = ST_OK;
        switch (code) {
        case 1:
            status = ops_register(&registry, &journal, args, argc, &out);
            break;
        case 2:
            status = ops_append(&registry, &journal, args, argc, &out);
            break;
        case 3:
            status = ops_update(&registry, &journal, args, argc, &out);
            break;
        case 4:
            status = ops_remove(&registry, &journal, args, argc, &out);
            break;
        case 5:
            status = ops_rollback(&registry, &journal, args, argc, &out);
            break;
        case 6:
            handle_filter(&registry, args, argc);
            break;
        case 7:
            handle_report(&registry, args, argc);
            break;
        default:
            printf("ERR CMD\n");
            break;
        }
        if (status != ST_OK && out.count == 0) {
            out_push(&out, "ERR INTERNAL");
        }
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    jrn_destroy(&journal);
    reg_destroy(&registry);
    return 0;
}
