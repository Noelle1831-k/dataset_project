#include "app.h"

static void dispatch(Store *store, History *log, const Command *command) {
    if (command->op == EP_OP_ADD) {
        cmd_add(store, command, log);
    } else if (command->op == EP_OP_UPDATE) {
        cmd_update(store, command, log);
    } else if (command->op == EP_OP_DELETE) {
        cmd_delete(store, command, log);
    } else if (command->op == EP_OP_BUDGET) {
        cmd_budget(store, command, log);
    } else if (command->op == EP_OP_QUERY) {
        cmd_query(store, command);
    } else if (command->op == EP_OP_TOP) {
        cmd_top(store, command);
    } else if (command->op == EP_OP_REPORT) {
        cmd_report(store, command);
    } else if (command->op == EP_OP_UNDO) {
        history_undo(store, log);
    } else {
        emit_error(EP_ERR_CMD);
    }
}

int main(void) {
    Store store;
    History log;
    memset(&store, 0, sizeof(store));
    memset(&log, 0, sizeof(log));
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command command = parse_line(line);
        if (command.op == EP_OP_EMPTY) {
            continue;
        }
        if (command.op == EP_OP_QUIT) {
            break;
        }
        if (command.op == EP_OP_ERROR) {
            emit_error(command.error);
            continue;
        }
        dispatch(&store, &log, &command);
    }
    return 0;
}
