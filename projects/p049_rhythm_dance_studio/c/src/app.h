#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_LEN 64
#define MAX_TOKENS 16
#define MAX_INSTRUCTORS 64
#define MAX_CLASSES 64
#define MAX_BOOKINGS 20
#define MAX_HISTORY 32

typedef struct {
    char id[16];
    char name[32];
    int skill;
    int rate;
    int sessions;
    int revenue;
    int quality_sum;
} Instructor;

typedef struct {
    char id[16];
    char title[48];
    char instructor_id[16];
    int price;
    int capacity;
    char bookings[MAX_BOOKINGS][32];
    int booking_count;
    int sessions;
    int revenue;
    int students;
    int quality_sum;
} ClassRecord;

typedef struct {
    int cash;
    int payroll;
    Instructor instructors[MAX_INSTRUCTORS];
    int instructor_count;
    ClassRecord classes[MAX_CLASSES];
    int class_count;
} State;

int split_line(char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parse_int(const char *token, int low, int high, int *out);
bool valid_id(const char *token);
bool valid_text(const char *token, size_t limit);
int clamp_int(int value, int low, int high);

void state_init(State *state, int cash);
Instructor *find_instructor(State *state, const char *id);
ClassRecord *find_class(State *state, const char *id);
Instructor *add_instructor(State *state, const char *id, const char *name, int skill, int rate);
ClassRecord *add_class(State *state, const char *id, const char *title,
                       const char *instructor_id, int price, int capacity);
int booked_count(const ClassRecord *record);

const char *cmd_hire(State *state, int argc, char tokens[][TOKEN_LEN]);
const char *cmd_open(State *state, int argc, char tokens[][TOKEN_LEN]);
const char *cmd_book(State *state, int argc, char tokens[][TOKEN_LEN]);
const char *cmd_run(State *state, int argc, char tokens[][TOKEN_LEN]);

void clear_history(void);
void push_history(const State *state, const char *label);
int undo(State *state, char *label, size_t label_size);

void print_class(const ClassRecord *record);
void print_instructor(const Instructor *record);
void handle_query(State *state, int argc, char tokens[][TOKEN_LEN]);

void top_classes(State *state, int limit);
void top_instructors(State *state, int limit);

int median_value(int *values, int count);
void print_stats(State *state);

#endif
