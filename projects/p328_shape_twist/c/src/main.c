#include "app.h"

static Engine *handle_init(const Tokens *tokens, Engine *current) {
    destroy_engine(current);
    if (tokens->count != 4) {
        printf("ERR ARGS\n");
        return NULL;
    }
    int width = 0;
    int height = 0;
    if (!parse_bounded(tokens->items[1], 1, 40, &width) ||
        !parse_bounded(tokens->items[2], 1, 40, &height)) {
        printf("ERR INT\n");
        return NULL;
    }
    int mask = parse_mask(tokens->items[3]);
    if (mask < 0) {
        printf("ERR MASK\n");
        return NULL;
    }
    Engine *engine = create_engine(width, height, mask);
    if (engine == NULL) {
        printf("ERR STATE\n");
        return NULL;
    }
    printf("OK INIT %d %d %d\n", width, height, target_count(engine));
    return engine;
}

static void handle_piece(Engine *engine, const Tokens *tokens) {
    if (tokens->count != 5) {
        printf("ERR ARGS\n");
        return;
    }
    const char *piece_id = tokens->items[1];
    if (!valid_id(piece_id)) {
        printf("ERR ID\n");
        return;
    }
    char kind = 0;
    int rot = 0;
    int flip = 0;
    if (!parse_kind(tokens->items[2], &kind) ||
        !parse_bounded(tokens->items[3], 0, 3, &rot) ||
        !parse_bounded(tokens->items[4], 0, 1, &flip)) {
        printf("ERR PIECE\n");
        return;
    }
    Cell cells[MAX_CELLS];
    int count = orient_cells(kind, rot, flip, cells);
    int error = register_piece(engine, piece_id, kind, rot, flip, cells, count);
    if (error != ERR_NONE) {
        printf("ERR PIECE\n");
        return;
    }
    printf("OK PIECE %s %d\n", piece_id, count);
}

static void handle_place(Engine *engine, const Tokens *tokens) {
    if (tokens->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    const char *piece_id = tokens->items[1];
    if (!valid_id(piece_id)) {
        printf("ERR ID\n");
        return;
    }
    int anchor_x = 0;
    int anchor_y = 0;
    if (!parse_int(tokens->items[2], &anchor_x) || !parse_int(tokens->items[3], &anchor_y)) {
        printf("ERR INT\n");
        return;
    }
    int index = piece_index(engine, piece_id);
    if (index < 0) {
        printf("ERR PLACE\n");
        return;
    }
    Piece *piece = &engine->pieces[index];
    if (piece->placed) {
        printf("ERR PLACED\n");
        return;
    }
    int error = placement_error(engine, piece->cells, piece->cell_count, anchor_x, anchor_y);
    if (error != ERR_NONE) {
        printf("ERR %s\n", mutation_error_name(error));
        return;
    }
    commit_place(engine, index, anchor_x, anchor_y);
    int total = target_count(engine);
    int covered_now = 0;
    for (int y = 0; y < engine->height; y++) {
        for (int x = 0; x < engine->width; x++) {
            if (engine->target[y * engine->width + x] && engine->occupied[y * engine->width + x] != 0) {
                covered_now++;
            }
        }
    }
    printf("OK PLACE %s %d %d %d %d\n", piece_id, anchor_x, anchor_y, covered_now, total);
}

static void handle_undo(Engine *engine, const Tokens *tokens) {
    if (tokens->count > 3) {
        printf("ERR ARGS\n");
        return;
    }
    int steps = 1;
    if (tokens->count == 3 && !parse_int(tokens->items[2], &steps)) {
        printf("ERR ARGS\n");
        return;
    }
    int left = undo_steps(engine, steps);
    if (left < 0) {
        printf("ERR UNDO\n");
        return;
    }
    printf("OK UNDO %d %d\n", steps, left);
}

static void handle_query(Engine *engine, const Tokens *tokens) {
    if (tokens->count != 5) {
        printf("ERR ARGS\n");
        return;
    }
    int rect[4];
    if (!parse_rect(tokens, 1, engine->width, engine->height, rect)) {
        printf("ERR RECT\n");
        return;
    }
    ScanResult result = scan_rect(engine, rect[0], rect[1], rect[2], rect[3]);
    printf("QUERY %d %d %d %d %d\n", result.targets, result.covered,
        result.gaps, result.free_cells, result.cov_bp);
}

static void handle_rank(Engine *engine, const Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    int limit = 0;
    if (!parse_bounded(tokens->items[1], 1, 1000, &limit)) {
        printf("ERR RANGE\n");
        return;
    }
    RankRow *rows = NULL;
    int candidates = rank_candidates(engine, limit, &rows);
    int shown = limit;
    if (shown > candidates) {
        shown = candidates;
    }
    printf("RANK %d %d\n", shown, candidates);
    for (int i = 0; i < shown; i++) {
        printf("P %s %c %d %d %d\n", rows[i].id, rows[i].kind, rows[i].fits, rows[i].x, rows[i].y);
    }
    free(rows);
}

static void handle_stats(Engine *engine, const Tokens *tokens) {
    if (tokens->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    Stats stats = compute_stats(engine);
    char text[512];
    format_stats(&stats, text, sizeof(text));
    printf("%s\n", text);
}

static void dispatch(Engine *engine, const Tokens *tokens) {
    const char *command = tokens->items[0];
    if (strcmp(command, "PIECE") == 0) {
        handle_piece(engine, tokens);
    } else if (strcmp(command, "PLACE") == 0) {
        handle_place(engine, tokens);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(engine, tokens);
    } else if (strcmp(command, "QUERY") == 0) {
        handle_query(engine, tokens);
    } else if (strcmp(command, "RANK") == 0) {
        handle_rank(engine, tokens);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(engine, tokens);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Engine *engine = NULL;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        uppercase_token(tokens.items[0]);
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(tokens.items[0], "INIT") == 0) {
            engine = handle_init(&tokens, engine);
            continue;
        }
        if (engine == NULL) {
            printf("ERR STATE\n");
            continue;
        }
        dispatch(engine, &tokens);
    }
    destroy_engine(engine);
    return 0;
}
