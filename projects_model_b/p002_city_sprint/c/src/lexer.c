#include "common.h"

void err_set(Err *err, const char *code) {
    snprintf(err->code, sizeof(err->code), "%s", code);
}

const char *lex_value(const Command *command, const char *key) {
    int index;
    for (index = 0; index < command->pair_count; ++index) {
        if (strcmp(command->pairs[index].key, key) == 0) {
            return command->pairs[index].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_line(const char *line, Command *command, Err *err) {
    char work[LINE_LEN];
    char *cursor;
    size_t length = strlen(line);
    if (length >= sizeof(work)) length = sizeof(work) - 1;
    memcpy(work, line, length);
    work[length] = '\0';
    command->name[0] = '\0';
    command->pair_count = 0;
    cursor = work;
    while (isspace((unsigned char)*cursor)) ++cursor;
    if (*cursor == '\0') return ST_OK;
    {
        size_t index = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (index + 1 < sizeof(command->name)) {
                command->name[index++] = (char)toupper((unsigned char)*cursor);
            }
            ++cursor;
        }
        command->name[index] = '\0';
    }
    while (*cursor != '\0') {
        char *token;
        char *equal;
        Pair *pair;
        size_t key_length;
        size_t value_length;
        while (isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        token = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
        if (command->pair_count >= PAIR_MAX) {
            err_set(err, "SYNTAX");
            return ST_BAD_ARG;
        }
        equal = strchr(token, '=');
        if (equal == NULL || equal == token || *(equal + 1) == '\0'
            || strchr(equal + 1, '=') != NULL) {
            err_set(err, "SYNTAX");
            return ST_BAD_ARG;
        }
        key_length = (size_t)(equal - token);
        value_length = strlen(equal + 1);
        if (key_length >= KEY_LEN || value_length >= VALUE_LEN) {
            err_set(err, "SYNTAX");
            return ST_BAD_ARG;
        }
        pair = &command->pairs[command->pair_count];
        memcpy(pair->key, token, key_length);
        pair->key[key_length] = '\0';
        {
            size_t index;
            for (index = 0; index < key_length; ++index) {
                pair->key[index] = (char)tolower((unsigned char)pair->key[index]);
            }
        }
        memcpy(pair->value, equal + 1, value_length + 1);
        if (lex_value(command, pair->key) != NULL) {
            err_set(err, "DUP_KEY");
            return ST_BAD_ARG;
        }
        command->pair_count += 1;
    }
    return ST_OK;
}

bool lex_check_keys(const Command *command, const char *allowed[], int allowed_count, Err *err) {
    int index;
    for (index = 0; index < command->pair_count; ++index) {
        int choice;
        bool found = false;
        for (choice = 0; choice < allowed_count; ++choice) {
            if (strcmp(command->pairs[index].key, allowed[choice]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            err_set(err, "BAD_KEY");
            return false;
        }
    }
    return true;
}

bool lex_int(const Command *command, const char *key, int64_t minimum, int64_t maximum,
             bool required, int64_t fallback, int64_t *out, Err *err) {
    const char *text = lex_value(command, key);
    const char *cursor;
    int64_t value = 0;
    bool negative = false;
    if (text == NULL) {
        if (required) {
            err_set(err, "MISSING_ARG");
            return false;
        }
        *out = fallback;
        return true;
    }
    cursor = text;
    if (*cursor == '-') {
        negative = true;
        ++cursor;
    }
    if (*cursor == '\0') {
        err_set(err, "BAD_VALUE");
        return false;
    }
    while (*cursor != '\0') {
        int digit;
        if (!isdigit((unsigned char)*cursor)) {
            err_set(err, "BAD_VALUE");
            return false;
        }
        digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) {
            err_set(err, "RANGE");
            return false;
        }
        value = value * 10 + digit;
        ++cursor;
    }
    if (negative) value = -value;
    if (value < minimum || value > maximum) {
        err_set(err, "RANGE");
        return false;
    }
    *out = value;
    return true;
}

bool lex_id(const Command *command, const char *key, bool required, char *out, Err *err) {
    const char *text = lex_value(command, key);
    size_t index;
    int length;
    if (text == NULL) {
        if (required) {
            err_set(err, "MISSING_ARG");
            return false;
        }
        out[0] = '\0';
        return true;
    }
    length = (int)strlen(text);
    if (length < 1 || length > 12) {
        err_set(err, "BAD_ID");
        return false;
    }
    for (index = 0; index < (size_t)length; ++index) {
        char ch = text[index];
        if (!(ch >= 'a' && ch <= 'z') && !(ch >= '0' && ch <= '9') && ch != '_') {
            err_set(err, "BAD_ID");
            return false;
        }
    }
    memcpy(out, text, (size_t)length + 1);
    return true;
}

static void upper_copy(const char *text, char *out) {
    size_t index;
    for (index = 0; text[index] != '\0' && index + 1 < VALUE_LEN; ++index) {
        out[index] = (char)toupper((unsigned char)text[index]);
    }
    out[index] = '\0';
}

bool lex_car(const Command *command, const char *key, bool required, CarKind *out, Err *err) {
    const char *text = lex_value(command, key);
    char upper[VALUE_LEN];
    if (text == NULL) {
        if (required) {
            err_set(err, "MISSING_ARG");
            return false;
        }
        *out = CAR_VIPER;
        return true;
    }
    upper_copy(text, upper);
    if (!dom_car_from_text(upper, out)) {
        err_set(err, "BAD_CAR");
        return false;
    }
    return true;
}

bool lex_status(const Command *command, const char *key, bool required, RacerStatus *out, Err *err) {
    const char *text = lex_value(command, key);
    char upper[VALUE_LEN];
    if (text == NULL) {
        if (required) {
            err_set(err, "MISSING_ARG");
            return false;
        }
        *out = RS_READY;
        return true;
    }
    upper_copy(text, upper);
    if (!dom_status_from_text(upper, out)) {
        err_set(err, "BAD_STATUS");
        return false;
    }
    return true;
}

bool lex_weather(const Command *command, const char *key, bool required,
                 WeatherKind *out, Err *err) {
    const char *text = lex_value(command, key);
    char upper[VALUE_LEN];
    if (text == NULL) {
        if (required) {
            err_set(err, "MISSING_ARG");
            return false;
        }
        *out = WEATHER_DRY;
        return true;
    }
    upper_copy(text, upper);
    if (!dom_weather_from_text(upper, out)) {
        err_set(err, "BAD_WEATHER");
        return false;
    }
    return true;
}

bool lex_metric(const Command *command, const char *key, bool required, MetricKind *out, Err *err) {
    const char *text = lex_value(command, key);
    char upper[VALUE_LEN];
    if (text == NULL) {
        if (required) {
            err_set(err, "MISSING_ARG");
            return false;
        }
        *out = MET_NET;
        return true;
    }
    upper_copy(text, upper);
    if (!dom_metric_from_text(upper, out)) {
        err_set(err, "BAD_METRIC");
        return false;
    }
    return true;
}
