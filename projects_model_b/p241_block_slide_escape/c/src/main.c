#include "common.h"

static const char *const INIT_ALLOWED[] = {"w", "h", "start", "exit"};
static const char *const PLACE_ALLOWED[] = {"r", "c"};
static const char *const DIR_ALLOWED[] = {"dir"};
static const char *const CELL_ALLOWED[] = {"r", "c"};
static const char *const NEAR_ALLOWED[] = {"r", "c", "radius", "k"};
static const char *const TOP_ALLOWED[] = {"k", "by"};

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void upper_copy(const char *text, char *out, size_t cap) {
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < cap) {
        out[i] = (char)toupper((unsigned char)text[i]);
        i += 1;
    }
    out[i] = '\0';
}

static void make_tail(const Tokens *tokens, int start, Tokens *tail) {
    tail->count = 0;
    for (int i = start; i < tokens->count && tail->count < MAX_TOKENS; ++i) {
        strcpy(tail->items[tail->count], tokens->items[i]);
        tail->count += 1;
    }
}

static void handle_query(Engine *engine, const Tokens *tail) {
    if (tail->count == 0) {
        print_error("QUERY_ARGS");
        return;
    }
    if (!engine->ready) {
        print_error("NO_INIT");
        return;
    }
    char mode[16];
    Tokens rest;
    KV kv;
    long long row = 0;
    long long col = 0;
    upper_copy(tail->items[0], mode, sizeof(mode));
    make_tail(tail, 1, &rest);
    if (strcmp(mode, "CELL") == 0) {
        if (!lex_parse_kv(&rest, CELL_ALLOWED, 2, CELL_ALLOWED, 2, &kv)) {
            print_error("QUERY_ARGS");
            return;
        }
        if (lex_parse_int(kv_get(&kv, "r"), -INT_LIMIT, INT_LIMIT, &row) != ST_OK ||
            lex_parse_int(kv_get(&kv, "c"), -INT_LIMIT, INT_LIMIT, &col) != ST_OK) {
            print_error("QUERY_ARGS");
            return;
        }
        printf("CELL r=%lld c=%lld type=%s\n", row, col,
               srch_cell_kind(&engine->board, &engine->registry, (int)row, (int)col));
        return;
    }
    if (strcmp(mode, "NEAR") == 0) {
        if (!lex_parse_kv(&rest, NEAR_ALLOWED, 4, NEAR_ALLOWED, 4, &kv)) {
            print_error("QUERY_ARGS");
            return;
        }
        long long radius = 0;
        long long limit = 0;
        if (lex_parse_int(kv_get(&kv, "r"), -INT_LIMIT, INT_LIMIT, &row) != ST_OK ||
            lex_parse_int(kv_get(&kv, "c"), -INT_LIMIT, INT_LIMIT, &col) != ST_OK ||
            lex_parse_int(kv_get(&kv, "radius"), 0, MAX_RADIUS, &radius) != ST_OK ||
            lex_parse_int(kv_get(&kv, "k"), 1, MAX_TOP, &limit) != ST_OK) {
            print_error("QUERY_ARGS");
            return;
        }
        if (!dom_in_bounds(&engine->board, (int)row, (int)col)) {
            print_error("QUERY_BOUNDS");
            return;
        }
        BlockView found[MAX_BLOCKS];
        int count = srch_near(&engine->registry, (int)row, (int)col, (int)radius,
                              (int)limit, found, MAX_BLOCKS);
        printf("NEAR center=%lld,%lld radius=%lld count=%d\n", row, col, radius, count);
        for (int i = 0; i < count; ++i) {
            printf("BLOCK id=%d r=%d c=%d d=%d\n", found[i].id, found[i].row,
                   found[i].col, found[i].distance);
        }
        printf("END count=%d\n", count);
        return;
    }
    if (strcmp(mode, "TOP") == 0) {
        if (!lex_parse_kv(&rest, TOP_ALLOWED, 2, TOP_ALLOWED, 2, &kv)) {
            print_error("QUERY_ARGS");
            return;
        }
        long long limit = 0;
        if (lex_parse_int(kv_get(&kv, "k"), 1, MAX_TOP, &limit) != ST_OK) {
            print_error("QUERY_ARGS");
            return;
        }
        char by[16];
        upper_copy(kv_get(&kv, "by"), by, sizeof(by));
        if (strcmp(by, "ROW") != 0 && strcmp(by, "COL") != 0) {
            print_error("QUERY_ARGS");
            return;
        }
        const char *key = strcmp(by, "COL") == 0 ? "col" : "row";
        BlockView found[MAX_BLOCKS];
        int count = srch_top(&engine->registry, key, (int)limit, found, MAX_BLOCKS);
        printf("TOP k=%lld by=%s count=%d\n", limit, key, count);
        for (int i = 0; i < count; ++i) {
            printf("BLOCK id=%d r=%d c=%d\n", found[i].id, found[i].row, found[i].col);
        }
        printf("END count=%d\n", count);
        return;
    }
    print_error("QUERY_MODE");
}

static int run_command(Engine *engine, const Tokens *tokens) {
    char command[16];
    Tokens tail;
    KV kv;
    upper_copy(tokens->items[0], command, sizeof(command));
    make_tail(tokens, 1, &tail);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        printf("BYE\n");
        return 1;
    }
    if (strcmp(command, "INIT") == 0) {
        if (!lex_parse_kv(&tail, INIT_ALLOWED, 4, INIT_ALLOWED, 4, &kv)) {
            print_error("INIT_ARGS");
            return 0;
        }
        long long width = 0;
        long long height = 0;
        Pos start;
        Pos exit_pos;
        if (lex_parse_int(kv_get(&kv, "w"), 0, INT_LIMIT, &width) != ST_OK ||
            lex_parse_int(kv_get(&kv, "h"), 0, INT_LIMIT, &height) != ST_OK ||
            lex_parse_pair(kv_get(&kv, "start"), -INT_LIMIT, INT_LIMIT, &start) != ST_OK ||
            lex_parse_pair(kv_get(&kv, "exit"), -INT_LIMIT, INT_LIMIT, &exit_pos) != ST_OK) {
            print_error("INIT_ARGS");
            return 0;
        }
        const char *reason = ops_init(engine, (int)width, (int)height, start, exit_pos);
        if (reason != NULL) {
            print_error(reason);
            return 0;
        }
        printf("OK INIT w=%lld h=%lld start=%d,%d exit=%d,%d\n", width, height,
               start.row, start.col, exit_pos.row, exit_pos.col);
        return 0;
    }
    if (strcmp(command, "PLACE") == 0) {
        if (!lex_parse_kv(&tail, PLACE_ALLOWED, 2, PLACE_ALLOWED, 2, &kv)) {
            print_error("PLACE_ARGS");
            return 0;
        }
        long long row = 0;
        long long col = 0;
        if (lex_parse_int(kv_get(&kv, "r"), -INT_LIMIT, INT_LIMIT, &row) != ST_OK ||
            lex_parse_int(kv_get(&kv, "c"), -INT_LIMIT, INT_LIMIT, &col) != ST_OK) {
            print_error("PLACE_ARGS");
            return 0;
        }
        int block_id = 0;
        const char *reason = ops_place(engine, (int)row, (int)col, &block_id);
        if (reason != NULL) {
            print_error(reason);
            return 0;
        }
        printf("OK PLACE id=%d r=%lld c=%lld blocks=%d\n", block_id, row, col,
               reg_count(&engine->registry));
        return 0;
    }
    if (strcmp(command, "MOVE") == 0) {
        if (!lex_parse_kv(&tail, DIR_ALLOWED, 1, DIR_ALLOWED, 1, &kv)) {
            print_error("MOVE_ARGS");
            return 0;
        }
        MoveInfo info = {0, 0, 0};
        const char *reason = ops_move(engine, kv_get(&kv, "dir"), &info);
        if (reason != NULL) {
            print_error(reason);
            return 0;
        }
        printf("OK MOVE r=%d c=%d shifted=%d moves=%d status=%s\n", info.row, info.col,
               info.shifted, engine->board.moves, engine->board.status);
        return 0;
    }
    if (strcmp(command, "UNDO") == 0) {
        const char *const allowed[] = {"n"};
        kv.count = 0;
        if (tail.count > 0 && !lex_parse_kv(&tail, allowed, 1, NULL, 0, &kv)) {
            print_error("UNDO_ARGS");
            return 0;
        }
        int count = 1;
        if (kv_get(&kv, "n") != NULL) {
            long long decoded = 0;
            if (lex_parse_int(kv_get(&kv, "n"), 1, MAX_UNDO, &decoded) != ST_OK) {
                print_error("UNDO_ARGS");
                return 0;
            }
            count = (int)decoded;
        }
        int actual = 0;
        const char *reason = ops_undo(engine, count, &actual);
        if (reason != NULL) {
            print_error(reason);
            return 0;
        }
        printf("OK UNDO reverted=%d moves=%d status=%s\n", actual,
               engine->board.moves, engine->board.status);
        return 0;
    }
    if (strcmp(command, "STATE") == 0) {
        if (tail.count > 0) {
            print_error("SYNTAX");
            return 0;
        }
        if (!engine->ready) {
            print_error("NO_INIT");
            return 0;
        }
        BlockView blocks[MAX_BLOCKS];
        int count = srch_sorted(&engine->registry, blocks, MAX_BLOCKS);
        char header[192];
        met_state_header(&engine->board, count, header, sizeof(header));
        printf("%s\n", header);
        for (int i = 0; i < count; ++i) {
            printf("BLOCK id=%d r=%d c=%d\n", blocks[i].id, blocks[i].row, blocks[i].col);
        }
        printf("END blocks=%d\n", count);
        return 0;
    }
    if (strcmp(command, "QUERY") == 0) {
        handle_query(engine, &tail);
        return 0;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (tail.count > 0) {
            print_error("SYNTAX");
            return 0;
        }
        if (!engine->ready) {
            print_error("NO_INIT");
            return 0;
        }
        met_print_report(&engine->board, &engine->journal, reg_count(&engine->registry));
        return 0;
    }
    print_error("UNKNOWN_CMD");
    return 0;
}

int main(void) {
    static Engine engine;
    char line[256];
    ops_reset(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        int count = lex_tokenize(line, &tokens);
        if (count < 0) {
            print_error("SYNTAX");
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (run_command(&engine, &tokens)) {
            break;
        }
    }
    return 0;
}
