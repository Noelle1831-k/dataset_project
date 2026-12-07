#include "app.h"

static int is_ascii_alnum(int ch)
{
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    return 0;
}

char upper_char(char ch)
{
    if (ch >= 'a' && ch <= 'z') {
        return (char)(ch - 'a' + 'A');
    }
    return ch;
}

void upper_copy(char *dst, const char *src, int cap)
{
    int i = 0;
    while (src[i] != '\0' && i < cap - 1) {
        dst[i] = upper_char(src[i]);
        i++;
    }
    dst[i] = '\0';
}

int valid_token(const char *text)
{
    int length = (int)strlen(text);
    if (length < 1 || length > 24) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        int ch = (unsigned char)text[i];
        if (!is_ascii_alnum(ch) && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int parse_int(const char *text, long long *out)
{
    int start = 0;
    int sign = 1;
    long long value = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    for (int i = start; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        value = value * 10 + (text[i] - '0');
        if (value > 1000000000000LL) {
            return 0;
        }
    }
    value *= sign;
    if (value < -1000000000000LL || value > 1000000000000LL) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_bounded(const char *text, int low, int high, int *out,
                  const char **error)
{
    long long value = 0;
    if (!parse_int(text, &value)) {
        *error = "ARG";
        return 0;
    }
    if (value < low || value > high) {
        *error = "RANGE";
        return 0;
    }
    *out = (int)value;
    *error = "";
    return 1;
}

int mode_code(const char *text)
{
    char name[MODE_MAX];
    upper_copy(name, text, MODE_MAX);
    if (strcmp(name, "WALK") == 0) {
        return 0;
    }
    if (strcmp(name, "BIKE") == 0) {
        return 15;
    }
    if (strcmp(name, "BUS") == 0) {
        return 40;
    }
    if (strcmp(name, "CAR") == 0) {
        return 80;
    }
    return -1;
}

int mode_ok(const char *text)
{
    return strcmp(text, "*") == 0 || mode_code(text) >= 0;
}

int field_index(const char *text)
{
    static const char *fields[7] = {"MODE", "ORIGIN", "DEST", "DIST",
                                    "MINUTES", "COST", "TRAFFIC"};
    char name[16];
    int index = 0;
    upper_copy(name, text, 16);
    while (index < 7) {
        if (strcmp(name, fields[index]) == 0) {
            return index;
        }
        index++;
    }
    return -1;
}

int parse_route_args(char **args, int nargs, Route *out, const char **error)
{
    struct NumericSpec {
        const char *token;
        int low;
        int high;
        int *slot;
    };
    int codes[4];
    struct NumericSpec specs[4];
    if (nargs != 8) {
        *error = "SYNTAX";
        return 0;
    }
    if (!valid_token(args[0]) || !valid_token(args[2]) ||
        !valid_token(args[3])) {
        *error = "ARG";
        return 0;
    }
    codes[0] = mode_code(args[1]);
    if (codes[0] < 0) {
        *error = "MODE";
        return 0;
    }
    memset(out, 0, sizeof(Route));
    strcpy(out->id, args[0]);
    strcpy(out->origin, args[2]);
    strcpy(out->dest, args[3]);
    specs[0].token = args[4];
    specs[0].low = 1;
    specs[0].high = 1000000;
    specs[0].slot = &out->dist;
    specs[1].token = args[5];
    specs[1].low = 1;
    specs[1].high = 10000;
    specs[1].slot = &out->minutes;
    specs[2].token = args[6];
    specs[2].low = 0;
    specs[2].high = 1000000;
    specs[2].slot = &out->cost;
    specs[3].token = args[7];
    specs[3].low = 0;
    specs[3].high = 100;
    specs[3].slot = &out->traffic;
    for (int i = 0; i < 4; i++) {
        if (!parse_bounded(specs[i].token, specs[i].low, specs[i].high,
                           specs[i].slot, error)) {
            return 0;
        }
    }
    upper_copy(out->mode, args[1], MODE_MAX);
    *error = "";
    return 1;
}

void set_error(char *out, int cap, const char *code)
{
    snprintf(out, (size_t)cap, "ERR %s", code);
}
