#include "app.h"

static bool handle_report(const State *state, char words[][MAX_TOKEN], int nwords,
                          char *output, size_t output_size) {
    if (nwords < 2) {
        set_error("ARG");
        return false;
    }
    char mode[MAX_TOKEN];
    normalize_upper(words[1], mode);
    if (strcmp(mode, "STATE") == 0) {
        if (nwords != 2) {
            set_error("ARG");
            return false;
        }
        state_line(state, output, output_size);
        return true;
    }
    if (strcmp(mode, "STATS") == 0) {
        if (nwords != 2) {
            set_error("ARG");
            return false;
        }
        stats_line(state, output, output_size);
        return true;
    }
    if (strcmp(mode, "TOP") == 0) {
        if (nwords != 3) {
            set_error("ARG");
            return false;
        }
        int count = 0;
        if (!parse_int(words[2], 1, 200, &count)) {
            return false;
        }
        top_line(state, count, output, output_size);
        return true;
    }
    if (strcmp(mode, "FILTER") == 0) {
        if (nwords != 5) {
            set_error("ARG");
            return false;
        }
        Employee found[MAX_EMPLOYEES];
        int count = filter_employees(state, words[2], words[3], words[4], found);
        if (count < 0) {
            return false;
        }
        filter_line(found, count, output, output_size);
        return true;
    }
    set_error("REPORT");
    return false;
}

static bool route(State *state, History *history, char words[][MAX_TOKEN], int nwords,
                  char *output, size_t output_size) {
    char command[MAX_TOKEN];
    normalize_upper(words[0], command);
    if (strcmp(command, "INIT") == 0) {
        if (nwords != 3) {
            set_error("ARG");
            return false;
        }
        int capacity = 0;
        int budget = 0;
        if (!parse_int(words[1], 1, 200, &capacity)
            || !parse_int(words[2], 0, 1000000, &budget)) {
            return false;
        }
        State next = fresh_state(capacity, budget);
        *state = next;
        history_reset(history);
        snprintf(output, output_size, "OK INIT %d %d", capacity, budget);
        return true;
    }
    if (!require_ready(state)) {
        return false;
    }
    if (strcmp(command, "HIRE") == 0) {
        Snapshot snapshot;
        history_make_snapshot(state, "HIRE", &snapshot);
        if (!cmd_hire(state, words, nwords)) {
            return false;
        }
        history_push(history, &snapshot);
        snprintf(output, output_size, "OK HIRE %s", words[1]);
        return true;
    }
    if (strcmp(command, "ACT") == 0) {
        if (nwords < 4) {
            set_error("ARG");
            return false;
        }
        Snapshot snapshot;
        history_make_snapshot(state, "ACT", &snapshot);
        if (!cmd_act(state, words, nwords)) {
            return false;
        }
        history_push(history, &snapshot);
        char action[MAX_TOKEN];
        normalize_upper(words[2], action);
        size_t i = 0;
        while (action[i] != '\0') {
            if (action[i] >= 'A' && action[i] <= 'Z') {
                action[i] = (char)(action[i] - 'A' + 'a');
            }
            i += 1;
        }
        snprintf(output, output_size, "OK ACT %s %s", words[1], action);
        return true;
    }
    if (strcmp(command, "FIRE") == 0) {
        if (nwords != 2) {
            set_error("ARG");
            return false;
        }
        Snapshot snapshot;
        history_make_snapshot(state, "FIRE", &snapshot);
        if (!cmd_fire(state, words[1])) {
            return false;
        }
        history_push(history, &snapshot);
        snprintf(output, output_size, "OK FIRE %s", words[1]);
        return true;
    }
    if (strcmp(command, "TICK") == 0) {
        if (nwords != 2) {
            set_error("ARG");
            return false;
        }
        int weeks = 0;
        if (!parse_int(words[1], 1, 52, &weeks)) {
            return false;
        }
        Snapshot snapshot;
        history_make_snapshot(state, "TICK", &snapshot);
        int payroll = 0;
        if (!cmd_tick(state, weeks, &payroll)) {
            return false;
        }
        history_push(history, &snapshot);
        tick_line(state, payroll, output, output_size);
        return true;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (nwords != 1) {
            set_error("ARG");
            return false;
        }
        char label[8];
        if (!history_restore(history, state, label, sizeof(label))) {
            return false;
        }
        snprintf(output, output_size, "OK UNDO %s", label);
        return true;
    }
    if (strcmp(command, "REPORT") == 0) {
        return handle_report(state, words, nwords, output, output_size);
    }
    set_error("CMD");
    return false;
}

int main(void) {
    State state = fresh_state(0, 0);
    state.ready = false;
    History history;
    history_init(&history);
    char line[2048];
    char words[MAX_WORDS][MAX_TOKEN];
    char output[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int nwords = split_line(line, words, MAX_WORDS);
        if (nwords == 0) {
            continue;
        }
        char command[MAX_TOKEN];
        normalize_upper(words[0], command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (route(&state, &history, words, nwords, output, sizeof(output))) {
            printf("%s\n", output);
        } else {
            printf("ERR %s\n", get_error());
        }
    }
    return 0;
}
