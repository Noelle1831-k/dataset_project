#include "app.h"

void dispatch(Registry *store, Journal *journal, char *tokens[], int ntokens,
              Response *response) {
    char command[24];
    upper_copy(tokens[0], command, sizeof(command));
    char *args[SP_MAX_TOKENS];
    int nargs = 0;
    int index = 1;
    while (index < ntokens) {
        args[nargs] = tokens[index];
        nargs += 1;
        index += 1;
    }
    int scan = 0;
    while (scan < nargs) {
        if (args[scan][0] == '\0') {
            response_push(response, "ERR SYNTAX");
            return;
        }
        scan += 1;
    }
    if (strcmp(command, "ADD") == 0) {
        add_port(store, journal, args, nargs, response);
    } else if (strcmp(command, "UPD") == 0) {
        update_port(store, journal, args, nargs, response);
    } else if (strcmp(command, "DEL") == 0) {
        delete_port(store, journal, args, nargs, response);
    } else if (strcmp(command, "CONN") == 0) {
        connect_port(store, journal, args, nargs, response);
    } else if (strcmp(command, "LIST") == 0) {
        list_ports(store, args, nargs, response);
    } else if (strcmp(command, "SCAN") == 0) {
        range_scan(store, args, nargs, response);
    } else if (strcmp(command, "TOP") == 0) {
        top_ports(store, args, nargs, response);
    } else if (strcmp(command, "STATS") == 0) {
        if (nargs != 0) {
            response_push(response, "ERR ARG");
        } else {
            stats(store, response);
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (nargs != 0) {
            response_push(response, "ERR ARG");
        } else {
            undo(store, journal, response);
        }
    } else {
        response_push(response, "ERR SYNTAX");
    }
}

int run(void) {
    static Registry store;
    static Journal journal;
    new_store(&store);
    journal_init(&journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[SP_MAX_TOKENS];
        int ntokens = tokenize(line, tokens, SP_MAX_TOKENS);
        if (ntokens == 0) {
            continue;
        }
        char command[24];
        upper_copy(tokens[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        Response response;
        response_init(&response);
        dispatch(&store, &journal, tokens, ntokens, &response);
        int index = 0;
        while (index < response.count) {
            printf("%s\n", response.lines[index]);
            index += 1;
        }
    }
    return 0;
}

int main(void) {
    return run();
}
