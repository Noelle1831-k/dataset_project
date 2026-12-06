#include "app.h"

static void main_error(Lines *output, const char *code) {
    output->ok = 0;
    output->count = 1;
    snprintf(output->lines[0], LINE_LEN, "ERR %s", code);
}

int dispatch(World *world, char tokens[][TOKEN_LEN], int count, Lines *output) {
    const char *command = tokens[0];
    output->ok = 0;
    output->count = 0;
    if (strcmp(command, "INIT") == 0) {
        if (count != 1) {
            main_error(output, "ARGS");
            return 0;
        }
        store_clear(world);
        history_clear();
        output->ok = 1;
        output->count = 1;
        snprintf(output->lines[0], LINE_LEN, "INIT");
        return 0;
    }
    Result result;
    if (strcmp(command, "ADD") == 0) {
        result = mutations_add(world, tokens, count);
    } else if (strcmp(command, "BUILD") == 0) {
        result = mutations_build(world, tokens, count);
    } else if (strcmp(command, "RAID") == 0) {
        result = mutations_raid(world, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        result = history_undo(world, tokens, count);
    } else if (strcmp(command, "QUERY") == 0) {
        *output = query_command(world, tokens, count);
        return 0;
    } else if (strcmp(command, "RANK") == 0) {
        *output = ranking_command(world, tokens, count);
        return 0;
    } else {
        main_error(output, "CMD");
        return 0;
    }
    if (result.ok) {
        output->ok = 1;
        output->count = 1;
        snprintf(output->lines[0], LINE_LEN, "%s", result.message);
    } else {
        main_error(output, result.message);
    }
    return 0;
}

int run_stream(void) {
    World world;
    store_init(&world);
    char line[8192];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = parser_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR ARGS\n");
            continue;
        }
        Lines output;
        dispatch(&world, tokens, count, &output);
        for (int index = 0; index < output.count; index += 1) {
            printf("%s\n", output.lines[index]);
        }
    }
    return 0;
}

int main(void) {
    return run_stream();
}
