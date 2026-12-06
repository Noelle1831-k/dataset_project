#include "app.h"
#include <ctype.h>

int split_line(const char *line, char tokens[][MAX_TOKEN], int cap) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        char value[MAX_TOKEN];
        size_t used = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (used + 1 < MAX_TOKEN) {
                value[used] = line[index];
                used += 1;
            }
            index += 1;
        }
        value[used] = '\0';
        if (count < cap) {
            copy_text(tokens[count], MAX_TOKEN, value);
            count += 1;
        }
    }
    return count;
}

bool parse_integer(const char *text, int *value) {
    if (text[0] == '\0') {
        return false;
    }
    size_t index = text[0] == '-' ? 1 : 0;
    if (text[index] == '\0') {
        return false;
    }
    long long number = 0;
    while (text[index] != '\0') {
        if (!isdigit((unsigned char)text[index])) {
            return false;
        }
        number = number * 10 + (text[index] - '0');
        if (number > 2000000000LL) {
            return false;
        }
        index += 1;
    }
    if (text[0] == '-') {
        number = -number;
    }
    *value = (int)number;
    return true;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char ch = text[index];
        if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-')) {
            return false;
        }
        index += 1;
    }
    return true;
}

static bool valid_category(const char *text) {
    return strcmp(text, "strength") == 0 || strcmp(text, "cardio") == 0 ||
           strcmp(text, "mobility") == 0;
}

static bool valid_equipment(const char *text) {
    return strcmp(text, "none") == 0 || strcmp(text, "home") == 0 ||
           strcmp(text, "gym") == 0;
}

const char *parse_exercise(char tokens[][MAX_TOKEN], int count, int start, Exercise *out) {
    if (count - start != 7) {
        return "SYNTAX";
    }
    const char *id = tokens[start];
    const char *name = tokens[start + 1];
    const char *category = tokens[start + 2];
    const char *equipment = tokens[start + 5];
    if (!valid_id(id) || !valid_id(name)) {
        return "BAD_ID";
    }
    if (!valid_category(category)) {
        return "BAD_CATEGORY";
    }
    if (!valid_equipment(equipment)) {
        return "BAD_EQUIPMENT";
    }
    int minutes = 0;
    int intensity = 0;
    int calories = 0;
    if (!parse_integer(tokens[start + 3], &minutes) ||
        !parse_integer(tokens[start + 4], &intensity) ||
        !parse_integer(tokens[start + 6], &calories)) {
        return "BAD_RANGE";
    }
    if (minutes < 1 || minutes > 240 || intensity < 1 || intensity > 5 ||
        calories < 0 || calories > 5000) {
        return "BAD_RANGE";
    }
    memset(out, 0, sizeof(Exercise));
    copy_text(out->id, MAX_ID + 1, id);
    copy_text(out->name, MAX_ID + 1, name);
    copy_text(out->category, 16, category);
    copy_text(out->equipment, 16, equipment);
    out->minutes = minutes;
    out->intensity = intensity;
    out->calories = calories;
    return NULL;
}

const char *parse_profile(char tokens[][MAX_TOKEN], int count, int start, User *out) {
    if (count - start != 5) {
        return "SYNTAX";
    }
    const char *id = tokens[start];
    const char *goal = tokens[start + 2];
    const char *equipment = tokens[start + 4];
    if (!valid_id(id)) {
        return "BAD_ID";
    }
    bool known_goal = strcmp(goal, "strength") == 0 || strcmp(goal, "cardio") == 0 ||
                      strcmp(goal, "weight") == 0 || strcmp(goal, "flex") == 0;
    if (!known_goal) {
        return "BAD_CATEGORY";
    }
    if (!valid_equipment(equipment)) {
        return "BAD_EQUIPMENT";
    }
    int level = 0;
    int maximum = 0;
    if (!parse_integer(tokens[start + 1], &level) ||
        !parse_integer(tokens[start + 3], &maximum)) {
        return "BAD_RANGE";
    }
    if (level < 1 || level > 5 || maximum < 5 || maximum > 600) {
        return "BAD_RANGE";
    }
    memset(out, 0, sizeof(User));
    copy_text(out->id, MAX_ID + 1, id);
    copy_text(out->goal, 16, goal);
    copy_text(out->equipment, 16, equipment);
    out->level = level;
    out->max_minutes = maximum;
    return NULL;
}

int equipment_tier(const char *name) {
    if (strcmp(name, "none") == 0) {
        return 0;
    }
    if (strcmp(name, "home") == 0) {
        return 1;
    }
    return strcmp(name, "gym") == 0 ? 2 : -1;
}

int goal_bonus(const char *goal, const char *category) {
    if (strcmp(goal, "strength") == 0) {
        return strcmp(category, "strength") == 0 ? 120 :
               (strcmp(category, "cardio") == 0 ? 20 : 30);
    }
    if (strcmp(goal, "cardio") == 0) {
        return strcmp(category, "cardio") == 0 ? 120 :
               (strcmp(category, "strength") == 0 ? 40 : 20);
    }
    if (strcmp(goal, "weight") == 0) {
        return strcmp(category, "mobility") == 0 ? 20 : 75;
    }
    return strcmp(category, "mobility") == 0 ? 120 :
           (strcmp(category, "cardio") == 0 ? 30 : 20);
}
