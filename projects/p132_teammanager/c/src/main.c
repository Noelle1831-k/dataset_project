#include "app.h"

static void upper_head(char *text) {
    size_t i;
    for (i = 0; text[i] != '\0'; i += 1) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

static int dispatch(TeamState *state, const char *line, Out *out) {
    char tokens[TOKEN_MAX][TOKEN_LEN];
    int count;
    int i;
    out_reset(out);
    for (i = 0; i < TOKEN_MAX; i += 1) {
        tokens[i][0] = '\0';
    }
    count = tokenize(line, tokens, TOKEN_MAX);
    if (count == 0) {
        return 1;
    }
    upper_head(tokens[0]);
    if (strcmp(tokens[0], "QUIT") == 0) {
        return 0;
    }
    if (strcmp(tokens[0], "INIT") == 0) {
        cmd_init(state, tokens, count, out);
    } else if (strcmp(tokens[0], "SIGN") == 0) {
        cmd_sign(state, tokens, count, out);
    } else if (strcmp(tokens[0], "TRAIN") == 0) {
        cmd_train(state, tokens, count, out);
    } else if (strcmp(tokens[0], "RELEASE") == 0) {
        cmd_release(state, tokens, count, out);
    } else if (strcmp(tokens[0], "MATCH") == 0) {
        cmd_match(state, tokens, count, out);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        cmd_undo(state, tokens, count, out);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        cmd_query(state, tokens, count, out);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        cmd_stats(state, tokens, count, out);
    } else if (strcmp(tokens[0], "STATE") == 0) {
        cmd_state(state, tokens, count, out);
    } else {
        out_push(out, "ERR CMD");
    }
    return 1;
}

int main(void) {
    static TeamState state;
    Out out;
    char line[2048];
    int keep_going = 1;
    int i;
    new_state(&state, 0, 0);
    while (keep_going && fgets(line, sizeof(line), stdin) != NULL) {
        keep_going = dispatch(&state, line, &out);
        for (i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}
