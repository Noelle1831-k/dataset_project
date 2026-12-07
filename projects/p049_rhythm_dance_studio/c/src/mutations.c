#include "app.h"

static char response[256];

const char *cmd_hire(State *state, int argc, char tokens[][TOKEN_LEN]) {
    if (argc != 5) {
        return "ERR SYNTAX";
    }
    const char *id = tokens[1];
    const char *name = tokens[2];
    if (!valid_id(id) || !valid_text(name, 31)) {
        return "ERR SYNTAX";
    }
    int skill = 0;
    int rate = 0;
    if (!parse_int(tokens[3], 0, 100, &skill) || !parse_int(tokens[4], 1, 100000, &rate)) {
        return "ERR RANGE";
    }
    if (find_instructor(state, id) != NULL) {
        return "ERR DUPLICATE";
    }
    if (state->instructor_count >= MAX_INSTRUCTORS) {
        return "ERR CAPACITY";
    }
    int cost = 100 + rate * 2;
    if (state->cash < cost) {
        return "ERR CASH";
    }
    char label[64];
    snprintf(label, sizeof(label), "HIRE %s", id);
    push_history(state, label);
    state->cash -= cost;
    add_instructor(state, id, name, skill, rate);
    snprintf(response, sizeof(response), "OK HIRED %s %d cost=%d", id, skill, cost);
    return response;
}

const char *cmd_open(State *state, int argc, char tokens[][TOKEN_LEN]) {
    if (argc != 6) {
        return "ERR SYNTAX";
    }
    const char *id = tokens[1];
    const char *title = tokens[2];
    const char *instructor_id = tokens[3];
    if (!valid_id(id) || !valid_text(title, 47) || !valid_id(instructor_id)) {
        return "ERR SYNTAX";
    }
    int price = 0;
    int capacity = 0;
    if (!parse_int(tokens[4], 1, 100000, &price) ||
        !parse_int(tokens[5], 1, 20, &capacity)) {
        return "ERR RANGE";
    }
    if (find_class(state, id) != NULL) {
        return "ERR DUPLICATE";
    }
    if (find_instructor(state, instructor_id) == NULL) {
        return "ERR NOT_FOUND";
    }
    if (state->class_count >= MAX_CLASSES) {
        return "ERR CAPACITY";
    }
    int cost = 50 + capacity * 10;
    if (state->cash < cost) {
        return "ERR CASH";
    }
    char label[64];
    snprintf(label, sizeof(label), "OPEN %s", id);
    push_history(state, label);
    state->cash -= cost;
    add_class(state, id, title, instructor_id, price, capacity);
    snprintf(response, sizeof(response), "OK OPENED %s cap=%d cost=%d", id, capacity, cost);
    return response;
}

const char *cmd_book(State *state, int argc, char tokens[][TOKEN_LEN]) {
    if (argc != 3) {
        return "ERR SYNTAX";
    }
    const char *id = tokens[1];
    const char *student = tokens[2];
    if (!valid_id(id) || !valid_text(student, 31)) {
        return "ERR SYNTAX";
    }
    ClassRecord *record = find_class(state, id);
    if (record == NULL) {
        return "ERR NOT_FOUND";
    }
    if (booked_count(record) >= record->capacity) {
        return "ERR FULL";
    }
    for (int index = 0; index < record->booking_count; index += 1) {
        if (strcmp(record->bookings[index], student) == 0) {
            return "ERR ALREADY_BOOKED";
        }
    }
    char label[64];
    snprintf(label, sizeof(label), "BOOK %s", id);
    push_history(state, label);
    snprintf(record->bookings[record->booking_count], sizeof(record->bookings[0]), "%s", student);
    record->booking_count += 1;
    snprintf(response, sizeof(response), "OK BOOKED %s count=%d", id, record->booking_count);
    return response;
}

const char *cmd_run(State *state, int argc, char tokens[][TOKEN_LEN]) {
    if (argc != 2 || !valid_id(tokens[1])) {
        return "ERR SYNTAX";
    }
    ClassRecord *record = find_class(state, tokens[1]);
    if (record == NULL) {
        return "ERR NOT_FOUND";
    }
    int students = booked_count(record);
    if (students == 0) {
        return "ERR EMPTY";
    }
    Instructor *instructor = find_instructor(state, record->instructor_id);
    if (instructor == NULL) {
        return "ERR NOT_FOUND";
    }
    int gross = record->price * students;
    int payroll = instructor->rate * ((students + 4) / 5);
    int raw_quality = 60 + instructor->skill / 2 - students * 2 - record->price / 500;
    int quality = clamp_int(raw_quality, 0, 100);
    char label[64];
    snprintf(label, sizeof(label), "RUN %s", record->id);
    push_history(state, label);
    int net = gross - payroll;
    state->cash += net;
    state->payroll += payroll;
    record->booking_count = 0;
    record->sessions += 1;
    record->revenue += gross;
    record->students += students;
    record->quality_sum += quality;
    instructor->sessions += 1;
    instructor->revenue += gross;
    instructor->quality_sum += quality;
    snprintf(response, sizeof(response), "OK RAN %s n=%d gross=%d payroll=%d net=%d quality=%d",
             record->id, students, gross, payroll, net, quality);
    return response;
}
