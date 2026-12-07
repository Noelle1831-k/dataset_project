#include "app.h"

void dispatch(Garage *garage, Timeline *timeline, const char *verb,
              const ArgList *args, Buffer *out) {
    Outcome outcome;
    memset(&outcome, 0, sizeof(Outcome));
    if (strcmp(verb, "CAR") == 0) {
        cmd_car(garage, args, &outcome);
        timeline_push(timeline, &outcome);
        buffer_append(out, outcome.text);
        return;
    }
    if (strcmp(verb, "UPGRADE") == 0) {
        cmd_upgrade(garage, args, &outcome);
        timeline_push(timeline, &outcome);
        buffer_append(out, outcome.text);
        return;
    }
    if (strcmp(verb, "RACE") == 0) {
        cmd_race(garage, args, &outcome);
        timeline_push(timeline, &outcome);
        buffer_append(out, outcome.text);
        return;
    }
    if (strcmp(verb, "FEAT") == 0) {
        cmd_feat(garage, args, &outcome);
        timeline_push(timeline, &outcome);
        buffer_append(out, outcome.text);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (args->count != 0) {
            buffer_append(out, "ERR BAD_ARG");
            return;
        }
        const char *action = timeline_undo(timeline, garage);
        if (action[0] == '\0') {
            buffer_append(out, "ERR NO_UNDO");
            return;
        }
        buffer_appendf(out, "OK UNDO %s", action);
        return;
    }
    if (strcmp(verb, "LIST") == 0) {
        cmd_list(garage, args, out);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        cmd_rank(garage, args, out);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        cmd_stats(garage, args, out);
        return;
    }
    buffer_append(out, "ERR BAD_CMD");
}

int main(void) {
    Garage garage;
    Timeline timeline;
    memset(&garage, 0, sizeof(Garage));
    memset(&timeline, 0, sizeof(Timeline));
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ArgList parsed;
        size_t count = tokenize(line, &parsed);
        if (count == 0) {
            continue;
        }
        char verb[TOKEN_BUF];
        upper_copy(verb, parsed.items[0]);
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        ArgList rest;
        rest.count = 0;
        size_t i = 1;
        while (i < parsed.count) {
            snprintf(rest.items[rest.count], TOKEN_BUF, "%s", parsed.items[i]);
            rest.count += 1;
            i += 1;
        }
        Buffer out;
        buffer_init(&out);
        dispatch(&garage, &timeline, verb, &rest, &out);
        if (out.len > 0) {
            printf("%s\n", out.data);
        }
        buffer_free(&out);
    }
    timeline_free(&timeline);
    garage_free(&garage);
    return 0;
}
