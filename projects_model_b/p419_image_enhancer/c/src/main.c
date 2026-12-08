#include "common.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static bool filter_name(const char *name) {
    return strcmp(name, "invert") == 0 || strcmp(name, "solarize") == 0
        || strcmp(name, "posterize") == 0 || strcmp(name, "threshold") == 0;
}

static void handle_create(char *tokens[], int count, Registry *registry) {
    if (count != 5 || !lex_valid_id(tokens[1])) {
        print_error("SYNTAX");
        return;
    }
    int width = 0;
    int height = 0;
    int seed = 0;
    if (!lex_parse_int(tokens[2], 1, MAX_DIM, &width)
        || !lex_parse_int(tokens[3], 1, MAX_DIM, &height)
        || !lex_parse_int(tokens[4], 0, 64, &seed)) {
        print_error("BAD_ARG");
        return;
    }
    if (reg_has(registry, tokens[1])) {
        print_error("EXISTS");
        return;
    }
    Image image = dom_build_image(tokens[1], width, height, seed);
    if (image.px == NULL || !reg_add(registry, &image)) {
        dom_free(&image);
        print_error("BAD_ARG");
        return;
    }
    printf("OK CREATE %s %d %d\n", image.id, image.w, image.h);
    dom_free(&image);
}

static void handle_apply(char *tokens[], int count, Registry *registry, Journal *journal) {
    if (count < 4 || !lex_valid_id(tokens[1])) {
        print_error("SYNTAX");
        return;
    }
    Image *current = reg_find(registry, tokens[1]);
    if (current == NULL) {
        print_error("NOT_FOUND");
        return;
    }
    Image updated;
    memset(&updated, 0, sizeof(updated));
    if (strcmp(tokens[2], "adjust") == 0 && count == 5) {
        int brightness = 0;
        int contrast = 0;
        if (!lex_parse_int(tokens[3], -100, 100, &brightness)
            || !lex_parse_int(tokens[4], -100, 100, &contrast)) {
            print_error("BAD_ARG");
            return;
        }
        updated = ops_adjust(current, brightness, contrast);
    } else if (strcmp(tokens[2], "filter") == 0 && count == 4) {
        if (!filter_name(tokens[3])) {
            print_error("BAD_ARG");
            return;
        }
        updated = ops_filter(current, tokens[3]);
    } else if (strcmp(tokens[2], "crop") == 0 && count == 7) {
        int x = 0;
        int y = 0;
        int width = 0;
        int height = 0;
        if (!lex_parse_int(tokens[3], 0, MAX_DIM, &x)
            || !lex_parse_int(tokens[4], 0, MAX_DIM, &y)
            || !lex_parse_int(tokens[5], 0, MAX_DIM, &width)
            || !lex_parse_int(tokens[6], 0, MAX_DIM, &height)
            || width < 1 || height < 1 || x + width > current->w
            || y + height > current->h) {
            print_error("BAD_ARG");
            return;
        }
        updated = ops_crop(current, x, y, width, height);
    } else if (strcmp(tokens[2], "resize") == 0 && count == 5) {
        int width = 0;
        int height = 0;
        if (!lex_parse_int(tokens[3], 1, MAX_DIM, &width)
            || !lex_parse_int(tokens[4], 1, MAX_DIM, &height)) {
            print_error("BAD_ARG");
            return;
        }
        updated = ops_resize(current, width, height);
    } else {
        print_error("SYNTAX");
        return;
    }
    if (updated.px == NULL) {
        print_error("BAD_ARG");
        return;
    }
    jrn_record(journal, current);
    const int64_t checksum = dom_checksum(&updated);
    reg_put(registry, &updated);
    printf("OK APPLY %s %s %d %d %" PRId64 "\n", updated.id, tokens[2],
           updated.w, updated.h, checksum);
    dom_free(&updated);
}

static void handle_inspect(char *tokens[], int count, Registry *registry) {
    if (count != 2 || !lex_valid_id(tokens[1])) {
        print_error("SYNTAX");
        return;
    }
    Image *image = reg_find(registry, tokens[1]);
    if (image == NULL) {
        print_error("NOT_FOUND");
        return;
    }
    char line[256];
    met_format_inspect(image, line, sizeof(line));
    puts(line);
}

static void handle_rank(char *tokens[], int count, Registry *registry) {
    if (count != 4 && count != 6) {
        print_error("SYNTAX");
        return;
    }
    const char *metric = tokens[1];
    const char *order = tokens[2];
    int top = 0;
    if ((strcmp(metric, "mean") != 0 && strcmp(metric, "min") != 0
         && strcmp(metric, "max") != 0 && strcmp(metric, "checksum") != 0)
        || (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0)
        || !lex_parse_int(tokens[3], 1, MAX_DIM, &top)) {
        print_error("BAD_ARG");
        return;
    }
    int min_width = 0;
    int max_width = MAX_DIM;
    if (count == 6) {
        if (!lex_parse_int(tokens[4], 0, MAX_DIM, &min_width)
            || !lex_parse_int(tokens[5], 0, MAX_DIM, &max_width)
            || min_width > max_width) {
            print_error("BAD_ARG");
            return;
        }
    }
    const size_t total = reg_count(registry);
    if (total == 0) {
        print_error("EMPTY");
        return;
    }
    Image **rows = (Image **)malloc(total * sizeof(Image *));
    if (rows == NULL) {
        print_error("BAD_ARG");
        return;
    }
    const size_t shown = srch_rank(registry, metric, order, top,
                                   min_width, max_width, rows, (int)total);
    if (shown == 0) {
        free(rows);
        print_error("EMPTY");
        return;
    }
    printf("OK RANK %s %s %zu %zu\n", metric, order, shown, shown);
    for (size_t index = 0; index < shown; index++) {
        char line[128];
        met_format_row((int)index + 1, rows[index], metric, line, sizeof(line));
        puts(line);
    }
    free(rows);
}

static void handle_rollback(char *tokens[], int count, Registry *registry,
                            Journal *journal) {
    if (count != 3 || !lex_valid_id(tokens[1])) {
        print_error("SYNTAX");
        return;
    }
    if (reg_find(registry, tokens[1]) == NULL) {
        print_error("NOT_FOUND");
        return;
    }
    int steps = 0;
    if (!lex_parse_int(tokens[2], 1, MAX_DEPTH, &steps)) {
        print_error("BAD_ARG");
        return;
    }
    Image snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    if (!jrn_take(journal, tokens[1], steps, &snapshot)) {
        print_error("HISTORY");
        return;
    }
    reg_put(registry, &snapshot);
    printf("OK ROLLBACK %s %d %zu\n", snapshot.id, steps,
           jrn_depth(journal, snapshot.id));
    dom_free(&snapshot);
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[1024];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        const int count = lex_split(line, tokens, MAX_TOKENS);
        if (count < 0) {
            print_error("SYNTAX");
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(tokens[0], "CREATE") == 0) {
            handle_create(tokens, count, &registry);
        } else if (strcmp(tokens[0], "APPLY") == 0) {
            handle_apply(tokens, count, &registry, &journal);
        } else if (strcmp(tokens[0], "INSPECT") == 0) {
            handle_inspect(tokens, count, &registry);
        } else if (strcmp(tokens[0], "RANK") == 0) {
            handle_rank(tokens, count, &registry);
        } else if (strcmp(tokens[0], "ROLLBACK") == 0) {
            handle_rollback(tokens, count, &registry, &journal);
        } else {
            print_error("SYNTAX");
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
