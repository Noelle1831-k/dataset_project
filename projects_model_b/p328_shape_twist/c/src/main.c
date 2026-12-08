#include "common.h"

static int dispatch_init(Engine *engine, Pair pairs[], int count, int decoded) {
    static const char *allowed[] = {"rows", "cols", "mask"};
    static const char *required[] = {"rows", "cols", "mask"};
    if (!lex_args_valid(pairs, count, decoded, allowed, 3, required, 3)) {
        printf("ERR ARG\n");
        return 0;
    }
    int rows = 0;
    int cols = 0;
    if (!lex_parse_int(lex_get(pairs, count, "rows"), 1, 12, &rows) ||
        !lex_parse_int(lex_get(pairs, count, "cols"), 1, 12, &cols)) {
        printf("ERR ARG\n");
        return 0;
    }
    int mask[MAX_ROWS][MAX_COLS];
    int target = 0;
    if (dom_parse_mask(lex_get(pairs, count, "mask"), rows, cols, mask,
                       &target) != ST_OK) {
        printf("ERR MASK\n");
        return 0;
    }
    ops_init(engine, rows, cols, mask);
    printf("OK INIT rows=%d cols=%d target=%d\n", rows, cols, target);
    return 0;
}

static int dispatch_place(Engine *engine, Pair pairs[], int count, int decoded) {
    static const char *allowed[] = {"id", "kind", "rot", "flip", "x", "y"};
    static const char *required[] = {"id", "kind", "x", "y"};
    if (!lex_args_valid(pairs, count, decoded, allowed, 6, required, 4)) {
        printf("ERR ARG\n");
        return 0;
    }
    char id[MAX_ID + 1];
    if (lex_parse_id(lex_get(pairs, count, "id"), id) != ST_OK) {
        printf("ERR ID\n");
        return 0;
    }
    int x = 0;
    int y = 0;
    int rot = 0;
    int flip = 0;
    const char *rot_text = lex_get(pairs, count, "rot");
    const char *flip_text = lex_get(pairs, count, "flip");
    if (!lex_parse_int(lex_get(pairs, count, "x"), 0, engine->state.cols - 1, &x) ||
        !lex_parse_int(lex_get(pairs, count, "y"), 0, engine->state.rows - 1, &y) ||
        !lex_parse_int(rot_text == NULL ? "0" : rot_text, 0, 3, &rot) ||
        !lex_parse_int(flip_text == NULL ? "0" : flip_text, 0, 1, &flip)) {
        printf("ERR ARG\n");
        return 0;
    }
    const char *kind_text = lex_get(pairs, count, "kind");
    char kind = strlen(kind_text) == 1 ? kind_text[0] : '\0';
    char out[MAX_LINE];
    ops_place(engine, id, kind, rot, flip, x, y, out);
    printf("%s\n", out);
    return 0;
}

static int dispatch_twist(Engine *engine, Pair pairs[], int count, int decoded) {
    static const char *allowed[] = {"id", "rot", "flip"};
    static const char *required[] = {"id"};
    int has_rot = lex_get(pairs, count, "rot") != NULL;
    int has_flip = lex_get(pairs, count, "flip") != NULL;
    if (!lex_args_valid(pairs, count, decoded, allowed, 3, required, 1) ||
        (!has_rot && !has_flip)) {
        printf("ERR ARG\n");
        return 0;
    }
    char id[MAX_ID + 1];
    if (lex_parse_id(lex_get(pairs, count, "id"), id) != ST_OK) {
        printf("ERR ID\n");
        return 0;
    }
    int rot = 0;
    int flip = 0;
    if (has_rot && !lex_parse_int(lex_get(pairs, count, "rot"), 0, 3, &rot)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (has_flip && !lex_parse_int(lex_get(pairs, count, "flip"), 0, 1, &flip)) {
        printf("ERR ARG\n");
        return 0;
    }
    char out[MAX_LINE];
    ops_twist(engine, id, has_rot, rot, has_flip, flip, out);
    printf("%s\n", out);
    return 0;
}

static int dispatch_remove(Engine *engine, Pair pairs[], int count, int decoded) {
    static const char *allowed[] = {"id"};
    static const char *required[] = {"id"};
    if (!lex_args_valid(pairs, count, decoded, allowed, 1, required, 1)) {
        printf("ERR ARG\n");
        return 0;
    }
    char id[MAX_ID + 1];
    if (lex_parse_id(lex_get(pairs, count, "id"), id) != ST_OK) {
        printf("ERR ID\n");
        return 0;
    }
    char out[MAX_LINE];
    ops_remove(engine, id, out);
    printf("%s\n", out);
    return 0;
}

static int dispatch_undo(Engine *engine, Pair pairs[], int count, int decoded) {
    static const char *allowed[] = {"steps"};
    if (!lex_args_valid(pairs, count, decoded, allowed, 1, NULL, 0)) {
        printf("ERR ARG\n");
        return 0;
    }
    const char *steps_text = lex_get(pairs, count, "steps");
    int steps = 0;
    if (!lex_parse_int(steps_text == NULL ? "1" : steps_text, 1, 1000, &steps)) {
        printf("ERR ARG\n");
        return 0;
    }
    char out[MAX_LINE];
    ops_undo(engine, steps, out);
    printf("%s\n", out);
    return 0;
}

static int handle_line(Engine *engine, const char *line) {
    char tokens[MAX_ARGS][LEX_TOKEN_MAX];
    int token_count = lex_tokenize(line, tokens, MAX_ARGS);
    if (token_count == 0) {
        return 0;
    }
    if (token_count < 0) {
        printf("ERR ARG\n");
        return 0;
    }
    const char *command = tokens[0];
    if (strchr(command, '=') != NULL) {
        printf("ERR UNKNOWN_CMD\n");
        return 0;
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (token_count != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        return 1;
    }
    if (strcmp(command, "INIT") != 0 && strcmp(command, "PLACE") != 0 &&
        strcmp(command, "TWIST") != 0 && strcmp(command, "REMOVE") != 0 &&
        strcmp(command, "EVAL") != 0 && strcmp(command, "UNDO") != 0 &&
        strcmp(command, "STATE") != 0) {
        printf("ERR UNKNOWN_CMD\n");
        return 0;
    }
    Pair pairs[MAX_ARGS];
    int pair_count = lex_decode_pairs(tokens, 1, token_count, pairs, MAX_ARGS);
    int decoded = pair_count >= 0;
    if (strcmp(command, "INIT") == 0) {
        return dispatch_init(engine, pairs, decoded ? pair_count : 0, decoded);
    }
    if (!engine->initialized) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    if (strcmp(command, "PLACE") == 0) {
        return dispatch_place(engine, pairs, decoded ? pair_count : 0, decoded);
    }
    if (strcmp(command, "TWIST") == 0) {
        return dispatch_twist(engine, pairs, decoded ? pair_count : 0, decoded);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return dispatch_remove(engine, pairs, decoded ? pair_count : 0, decoded);
    }
    if (strcmp(command, "UNDO") == 0) {
        return dispatch_undo(engine, pairs, decoded ? pair_count : 0, decoded);
    }
    if (!decoded || pair_count != 0) {
        printf("ERR ARG\n");
        return 0;
    }
    if (strcmp(command, "EVAL") == 0) {
        char out[MAX_LINE];
        ops_evaluate(engine, out);
        printf("%s\n", out);
    } else {
        char lines[MAX_STATE_LINES][MAX_LINE];
        int line_count = ops_state(engine, lines, MAX_STATE_LINES);
        for (int index = 0; index < line_count; index++) {
            printf("%s\n", lines[index]);
        }
    }
    return 0;
}

int main(void) {
    Engine engine;
    memset(&engine, 0, sizeof(engine));
    jrn_init(&engine.journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (handle_line(&engine, line)) {
            break;
        }
    }
    jrn_free(&engine.journal);
    return 0;
}
