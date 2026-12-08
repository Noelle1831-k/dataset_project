#include "common.h"

static int run_session(Operations *ops) {
    char line[FURY_LINE_CAP];
    int commands = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        bool stop = false;
        ops_execute(ops, line, &stop);
        commands += 1;
        if (stop) {
            break;
        }
    }
    return commands;
}

int main(void) {
    Operations ops;
    if (!ops_init(&ops)) {
        return 1;
    }
    run_session(&ops);
    ops_free(&ops);
    return 0;
}
