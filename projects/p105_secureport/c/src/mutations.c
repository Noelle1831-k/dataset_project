#include "app.h"

void add_port(Registry *store, Journal *journal, char *args[], int nargs,
              Response *response) {
    if (nargs != 5) {
        response_push(response, "ERR ARG");
        return;
    }
    const char *pid = args[0];
    const char *proto = args[2];
    const char *action = args[3];
    if (!valid_id(pid)) {
        response_push(response, "ERR ARG");
        return;
    }
    if (!valid_proto(proto)) {
        response_push(response, "ERR PROTO");
        return;
    }
    if (!valid_action(action)) {
        response_push(response, "ERR ACTION");
        return;
    }
    long long port = 0;
    long long score = 0;
    if (!parse_int(args[1], &port) || !parse_int(args[4], &score)) {
        response_push(response, "ERR INT");
        return;
    }
    if (!port_in_range(port) || !score_in_range(score)) {
        response_push(response, "ERR RANGE");
        return;
    }
    if (find_by_id(store, pid) >= 0) {
        response_push(response, "ERR DUP");
        return;
    }
    if (find_by_binding(store, port, proto) >= 0) {
        response_push(response, "ERR BUSY");
        return;
    }
    if (is_full(store)) {
        response_push(response, "ERR FULL");
        return;
    }
    Port item = new_port(pid, port, proto, action, score);
    insert_port(store, &item);
    journal_push(journal, "ADD", pid, &item);
    char line[SP_MAX_LINE];
    snprintf(line, sizeof(line), "OK ADD %s %lld %s %s %lld", pid, port, proto,
             action, score);
    response_push(response, line);
}

void update_port(Registry *store, Journal *journal, char *args[], int nargs,
                 Response *response) {
    if (nargs != 3) {
        response_push(response, "ERR ARG");
        return;
    }
    const char *pid = args[0];
    const char *field = args[1];
    const char *value = args[2];
    if (!valid_id(pid)) {
        response_push(response, "ERR ARG");
        return;
    }
    int index = find_by_id(store, pid);
    if (index < 0) {
        response_push(response, "ERR NOENT");
        return;
    }
    if (!is_field(field)) {
        response_push(response, "ERR FIELD");
        return;
    }
    Port snapshot = store->ports[index];
    Port *item = &store->ports[index];
    char shown[24];
    snprintf(shown, sizeof(shown), "%s", value);
    if (strcmp(field, "score") == 0) {
        long long score = 0;
        if (!parse_int(value, &score)) {
            response_push(response, "ERR INT");
            return;
        }
        if (!score_in_range(score)) {
            response_push(response, "ERR RANGE");
            return;
        }
        item->score = score;
        snprintf(shown, sizeof(shown), "%lld", score);
    } else if (strcmp(field, "action") == 0) {
        if (!valid_action(value)) {
            response_push(response, "ERR ACTION");
            return;
        }
        snprintf(item->action, sizeof(item->action), "%s", value);
    } else {
        if (!valid_proto(value)) {
            response_push(response, "ERR PROTO");
            return;
        }
        if (strcmp(value, item->proto) != 0) {
            if (find_by_binding(store, item->port, value) >= 0) {
                response_push(response, "ERR BUSY");
                return;
            }
        }
        snprintf(item->proto, sizeof(item->proto), "%s", value);
    }
    journal_push(journal, "UPD", pid, &snapshot);
    char line[SP_MAX_LINE];
    snprintf(line, sizeof(line), "OK UPD %s %s %s", pid, field, shown);
    response_push(response, line);
}

void delete_port(Registry *store, Journal *journal, char *args[], int nargs,
                 Response *response) {
    if (nargs != 1) {
        response_push(response, "ERR ARG");
        return;
    }
    const char *pid = args[0];
    if (!valid_id(pid)) {
        response_push(response, "ERR ARG");
        return;
    }
    int index = find_by_id(store, pid);
    if (index < 0) {
        response_push(response, "ERR NOENT");
        return;
    }
    Port snapshot = store->ports[index];
    remove_port(store, pid, NULL);
    journal_push(journal, "DEL", pid, &snapshot);
    char line[SP_MAX_LINE];
    snprintf(line, sizeof(line), "OK DEL %s", pid);
    response_push(response, line);
}

void connect_port(Registry *store, Journal *journal, char *args[], int nargs,
                  Response *response) {
    if (nargs != 3) {
        response_push(response, "ERR ARG");
        return;
    }
    const char *pid = args[0];
    if (!valid_id(pid)) {
        response_push(response, "ERR ARG");
        return;
    }
    int index = find_by_id(store, pid);
    if (index < 0) {
        response_push(response, "ERR NOENT");
        return;
    }
    long long nbytes = 0;
    if (!parse_int(args[1], &nbytes)) {
        response_push(response, "ERR INT");
        return;
    }
    if (!bytes_in_range(nbytes)) {
        response_push(response, "ERR RANGE");
        return;
    }
    const char *verdict = args[2];
    if (!valid_verdict(verdict)) {
        response_push(response, "ERR VERDICT");
        return;
    }
    Port snapshot = store->ports[index];
    Port *item = &store->ports[index];
    item->hits += 1;
    item->bytes += nbytes;
    if (strcmp(verdict, "DENY") == 0) {
        item->denied += 1;
        long long raised = item->score + 4 + nbytes / 512;
        if (raised > SP_MAX_SCORE) {
            raised = SP_MAX_SCORE;
        }
        item->score = raised;
        if (strcmp(item->action, "ALLOW") == 0 && raised >= 700) {
            snprintf(item->action, sizeof(item->action), "%s", "BLOCK");
        }
    } else {
        item->accepted += 1;
        if (item->score > 0) {
            item->score -= 1;
        }
    }
    journal_push(journal, "CONN", pid, &snapshot);
    char line[SP_MAX_LINE];
    snprintf(line, sizeof(line), "OK CONN %s %lld %lld %s", pid, item->hits,
             item->score, item->action);
    response_push(response, line);
}
