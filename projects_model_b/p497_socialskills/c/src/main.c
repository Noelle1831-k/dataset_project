#include "common.h"

static void emit_result(const Result *result) {
    for (int index = 0; index < result->count; ++index) {
        printf("%s\n", result->lines[index]);
    }
}

static int consume_stream(OperationEngine *engine, FILE *stream) {
    char line[INPUT_MAX];
    while (fgets(line, sizeof(line), stream) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = lex_split(line, tokens, TOKEN_MAX);
        if (count == 0) continue;
        Result result = ops_execute(engine, tokens, count);
        emit_result(&result);
        if (result.stop) return 0;
    }
    return 0;
}

int main(void) {
    OperationEngine engine;
    ops_init(&engine);
    int status = consume_stream(&engine, stdin);
    ops_free(&engine);
    return status;
}
