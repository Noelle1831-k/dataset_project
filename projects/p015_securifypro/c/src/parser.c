#include "app.h"

const char *CATEGORY_NAMES[CATEGORY_COUNT] = {"MALWARE", "PHISH", "FIREWALL", "INTRUSION"};

void copy_text(char *target, size_t capacity, const char *source) {
    size_t index = 0;
    if (capacity == 0) {
        return;
    }
    while (source[index] != '\0' && index + 1 < capacity) {
        target[index] = source[index];
        index += 1;
    }
    target[index] = '\0';
}

bool parse_integer(const char *text, long long *value) {
    size_t index = 0;
    long long result = 0;
    bool negative = false;
    if (text[0] == '\0') {
        return false;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    while (text[index] != '\0') {
        char digit = text[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        if (result > 1000000000000LL) {
            return false;
        }
        result = result * 10 + (digit - '0');
        index += 1;
    }
    *value = negative ? -result : result;
    return true;
}

void uppercase_copy(const char *text, char *target, size_t capacity) {
    size_t index = 0;
    while (text[index] != '\0' && index + 1 < capacity) {
        char value = text[index];
        if (value >= 'a' && value <= 'z') {
            value = (char)(value - 32);
        }
        target[index] = value;
        index += 1;
    }
    target[index] = '\0';
}

bool parse_category(const char *text, bool allow_all, char *target, size_t capacity) {
    char upper[16];
    int index = 0;
    uppercase_copy(text, upper, sizeof(upper));
    if (allow_all && strcmp(upper, "ALL") == 0) {
        copy_text(target, capacity, upper);
        return true;
    }
    while (index < CATEGORY_COUNT) {
        if (strcmp(upper, CATEGORY_NAMES[index]) == 0) {
            copy_text(target, capacity, CATEGORY_NAMES[index]);
            return true;
        }
        index += 1;
    }
    return false;
}

bool valid_source(const char *text) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length < 1 || length > SOURCE_LIMIT) {
        return false;
    }
    while (index < length) {
        char value = text[index];
        bool letter = (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z');
        bool digit = value >= '0' && value <= '9';
        bool mark = value == '.' || value == '_' || value == '-';
        if (!letter && !digit && !mark) {
            return false;
        }
        index += 1;
    }
    return true;
}

int category_weight(const char *category) {
    if (strcmp(category, "MALWARE") == 0) {
        return 5;
    }
    if (strcmp(category, "PHISH") == 0) {
        return 4;
    }
    if (strcmp(category, "FIREWALL") == 0) {
        return 3;
    }
    return 2;
}

RecordParse parse_record(char **args, int count) {
    RecordParse result;
    long long record_id = 0;
    long long severity = 0;
    memset(&result, 0, sizeof(result));
    if (count != 4) {
        result.error = "ARGS";
        return result;
    }
    if (!parse_integer(args[0], &record_id) || !parse_integer(args[1], &severity)) {
        result.error = "TYPE";
        return result;
    }
    if (record_id < 1 || record_id > 1000000 || severity < 1 || severity > 100) {
        result.error = "RANGE";
        return result;
    }
    if (!parse_category(args[2], false, result.record.category,
                        sizeof(result.record.category))) {
        result.error = "CAT";
        return result;
    }
    if (!valid_source(args[3])) {
        result.error = "SRC";
        return result;
    }
    result.record.id = (int)record_id;
    result.record.severity = (int)severity;
    copy_text(result.record.source, sizeof(result.record.source), args[3]);
    result.ok = true;
    return result;
}

IdParse parse_id(char **args, int count) {
    IdParse result;
    long long value = 0;
    memset(&result, 0, sizeof(result));
    if (count != 1) {
        result.error = "ARGS";
        return result;
    }
    if (!parse_integer(args[0], &value)) {
        result.error = "TYPE";
        return result;
    }
    if (value < 1 || value > 1000000) {
        result.error = "RANGE";
        return result;
    }
    result.value = (int)value;
    result.ok = true;
    return result;
}

ListParse parse_list(char **args, int count) {
    ListParse result;
    long long low = 0;
    long long high = 0;
    memset(&result, 0, sizeof(result));
    if (count != 3) {
        result.error = "ARGS";
        return result;
    }
    if (!parse_category(args[0], true, result.category, sizeof(result.category))) {
        result.error = "CAT";
        return result;
    }
    if (!parse_integer(args[1], &low) || !parse_integer(args[2], &high)) {
        result.error = "TYPE";
        return result;
    }
    if (low < 0 || high > 100 || low > high) {
        result.error = "RANGE";
        return result;
    }
    result.low = (int)low;
    result.high = (int)high;
    result.ok = true;
    return result;
}

NumberParse parse_limit(char **args, int count, int maximum) {
    NumberParse result;
    long long value = 0;
    memset(&result, 0, sizeof(result));
    if (count != 1) {
        result.error = "ARGS";
        return result;
    }
    if (!parse_integer(args[0], &value)) {
        result.error = "TYPE";
        return result;
    }
    if (value < 1 || value > maximum) {
        result.error = "RANGE";
        return result;
    }
    result.value = (int)value;
    result.ok = true;
    return result;
}

NumberParse parse_capacity(char **args, int count) {
    NumberParse result;
    long long value = 0;
    memset(&result, 0, sizeof(result));
    if (count != 1) {
        result.error = "ARGS";
        return result;
    }
    if (!parse_integer(args[0], &value)) {
        result.error = "TYPE";
        return result;
    }
    if (value < 0 || value > 500) {
        result.error = "RANGE";
        return result;
    }
    result.value = (int)value;
    result.ok = true;
    return result;
}
