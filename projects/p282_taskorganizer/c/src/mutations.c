#include "app.h"

bool validate_slot(int prio, int dur, int start, int deadline) {
    if (prio < 1 || prio > 5) {
        return false;
    }
    if (dur < 1 || dur > 480) {
        return false;
    }
    if (start < 0 || start > 100000) {
        return false;
    }
    if (deadline <= start || deadline > 200000) {
        return false;
    }
    return true;
}

void handle_add(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int nargs, char *out, int cap) {
    if (nargs != 6) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_id(tokens[0])) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    int prio = 0;
    int dur = 0;
    int start = 0;
    int deadline = 0;
    if (!parse_int(tokens[1], &prio) || !parse_int(tokens[2], &dur)) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    if (!parse_int(tokens[3], &start) || !parse_int(tokens[4], &deadline)) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    if (!valid_tag(tokens[5])) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    if (!validate_slot(prio, dur, start, deadline)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    if (find_task(store, tokens[0]) != NULL) {
        snprintf(out, (size_t)cap, "ERR DUP");
        return;
    }
    Task task;
    memset(&task, 0, sizeof(task));
    snprintf(task.id, sizeof(task.id), "%s", tokens[0]);
    snprintf(task.tag, sizeof(task.tag), "%s", tokens[5]);
    task.prio = prio;
    task.dur = dur;
    task.start = start;
    task.deadline = deadline;
    task.progress = 0;
    if (!insert_task(store, &task)) {
        snprintf(out, (size_t)cap, "ERR CAP");
        return;
    }
    push_record(journal, tokens[0], false, NULL);
    snprintf(out, (size_t)cap, "OK ADD %s", tokens[0]);
}

static bool parse_field_value(const char *field, const char *token, int *value, char *tag_out, int cap) {
    if (strcmp(field, "tag") == 0) {
        if (!valid_tag(token)) {
            return false;
        }
        snprintf(tag_out, (size_t)cap, "%s", token);
        return true;
    }
    if (strcmp(field, "prio") == 0) {
        return parse_int_in(token, 1, 5, value);
    }
    if (strcmp(field, "dur") == 0) {
        return parse_int_in(token, 1, 480, value);
    }
    if (strcmp(field, "start") == 0) {
        return parse_int_in(token, 0, 100000, value);
    }
    return parse_int_in(token, 1, 200000, value);
}

void handle_update(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int nargs, char *out, int cap) {
    if (nargs != 3) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_id(tokens[0])) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    Task *task = find_task(store, tokens[0]);
    if (task == NULL) {
        snprintf(out, (size_t)cap, "ERR NOTFOUND");
        return;
    }
    const char *field = tokens[1];
    if (strcmp(field, "prio") != 0 && strcmp(field, "dur") != 0 && strcmp(field, "start") != 0 && strcmp(field, "deadline") != 0 && strcmp(field, "tag") != 0) {
        snprintf(out, (size_t)cap, "ERR FIELD");
        return;
    }
    int value = 0;
    char tag_text[25];
    memset(tag_text, 0, sizeof(tag_text));
    if (!parse_field_value(field, tokens[2], &value, tag_text, 25)) {
        if (strcmp(field, "tag") == 0) {
            snprintf(out, (size_t)cap, "ERR SYNTAX");
        } else {
            snprintf(out, (size_t)cap, "ERR RANGE");
        }
        return;
    }
    Task updated = *task;
    int start = updated.start;
    int deadline = updated.deadline;
    if (strcmp(field, "start") == 0) {
        start = value;
    }
    if (strcmp(field, "deadline") == 0) {
        deadline = value;
    }
    if (deadline <= start) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    push_record(journal, tokens[0], true, task);
    if (strcmp(field, "tag") == 0) {
        snprintf(updated.tag, sizeof(updated.tag), "%s", tag_text);
    } else if (strcmp(field, "prio") == 0) {
        updated.prio = value;
    } else if (strcmp(field, "dur") == 0) {
        updated.dur = value;
    } else if (strcmp(field, "start") == 0) {
        updated.start = value;
    } else {
        updated.deadline = value;
    }
    replace_task(store, tokens[0], &updated);
    snprintf(out, (size_t)cap, "OK UPD %s", tokens[0]);
}

void handle_progress(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int nargs, char *out, int cap) {
    if (nargs != 2) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_id(tokens[0])) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    Task *task = find_task(store, tokens[0]);
    if (task == NULL) {
        snprintf(out, (size_t)cap, "ERR NOTFOUND");
        return;
    }
    int delta = 0;
    if (!parse_int_in(tokens[1], -100, 100, &delta)) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    Task updated = *task;
    push_record(journal, tokens[0], true, task);
    int total = updated.progress + delta;
    if (total < 0) {
        total = 0;
    }
    if (total > 100) {
        total = 100;
    }
    updated.progress = total;
    replace_task(store, tokens[0], &updated);
    snprintf(out, (size_t)cap, "OK PROG %s %d", tokens[0], total);
}

void handle_delete(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int nargs, char *out, int cap) {
    if (nargs != 1) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_id(tokens[0])) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    Task *task = find_task(store, tokens[0]);
    if (task == NULL) {
        snprintf(out, (size_t)cap, "ERR NOTFOUND");
        return;
    }
    Task snapshot = *task;
    push_record(journal, tokens[0], true, &snapshot);
    remove_task(store, tokens[0]);
    snprintf(out, (size_t)cap, "OK DEL %s", tokens[0]);
}
