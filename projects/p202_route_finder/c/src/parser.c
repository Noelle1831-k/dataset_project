#include "app.h"
#include <ctype.h>

static int parse_integer(const char *token, long long *out) {
    size_t start = 0;
    int negative = 0;
    long long value = 0;
    size_t index;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    for (index = start; token[index] != '\0'; index += 1) {
        if (!isdigit((unsigned char)token[index])) {
            return 0;
        }
        value = value * 10 + (token[index] - '0');
        if (value > 2147483647LL) {
            return -1;
        }
    }
    *out = negative ? -value : value;
    return 1;
}

const char *bounded_value(const char *token, int low, int high, int *out) {
    long long value = 0;
    int status = parse_integer(token, &value);
    if (status == 0) {
        return "BAD_ARGS";
    }
    if (status < 0 || value < low || value > high) {
        return "DOMAIN";
    }
    *out = (int)value;
    return NULL;
}

const char *parse_road_id(const char *token, char *out) {
    size_t length = strlen(token);
    size_t index;
    if (length == 0 || length > MAX_ID) {
        return "DOMAIN";
    }
    for (index = 0; index < length; index += 1) {
        if (!isalnum((unsigned char)token[index]) && token[index] != '_') {
            return "DOMAIN";
        }
    }
    strcpy(out, token);
    return NULL;
}

const char *parse_add(char **args, int n, Road *out) {
    const char *error;
    if (n != 6) {
        return "BAD_ARGS";
    }
    memset(out, 0, sizeof(*out));
    if ((error = parse_road_id(args[0], out->id)) != NULL) {
        return error;
    }
    if ((error = bounded_value(args[1], 1, 9999, &out->a)) != NULL) {
        return error;
    }
    if ((error = bounded_value(args[2], 1, 9999, &out->b)) != NULL) {
        return error;
    }
    if ((error = bounded_value(args[3], 1, 1000000, &out->distance)) != NULL) {
        return error;
    }
    if ((error = bounded_value(args[4], 1, 10, &out->traffic)) != NULL) {
        return error;
    }
    return bounded_value(args[5], 1, 10, &out->quality);
}

const char *parse_update(char **args, int n, Road *out) {
    const char *error;
    if (n != 4) {
        return "BAD_ARGS";
    }
    memset(out, 0, sizeof(*out));
    if ((error = parse_road_id(args[0], out->id)) != NULL) {
        return error;
    }
    if ((error = bounded_value(args[1], 1, 1000000, &out->distance)) != NULL) {
        return error;
    }
    if ((error = bounded_value(args[2], 1, 10, &out->traffic)) != NULL) {
        return error;
    }
    return bounded_value(args[3], 1, 10, &out->quality);
}

const char *parse_delete(char **args, int n, char *id) {
    if (n != 1) {
        return "BAD_ARGS";
    }
    return parse_road_id(args[0], id);
}

const char *parse_route(char **args, int n, RouteArgs *out) {
    const char *error;
    if (n != 2) {
        return "BAD_ARGS";
    }
    if ((error = bounded_value(args[0], 1, 9999, &out->src)) != NULL) {
        return error;
    }
    return bounded_value(args[1], 1, 9999, &out->dst);
}

const char *parse_rank(char **args, int n, RankArgs *out) {
    const char *error;
    if (n != 3) {
        return "BAD_ARGS";
    }
    if ((error = bounded_value(args[0], 1, 2000, &out->limit)) != NULL) {
        return error;
    }
    if ((error = bounded_value(args[1], 1, 10, &out->min_quality)) != NULL) {
        return error;
    }
    return bounded_value(args[2], 1, 10, &out->max_traffic);
}
