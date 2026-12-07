#include "app.h"

static int tokenize(char *text, char **tokens, int cap)
{
    int count = 0;
    char *scan = text;
    while (*scan != '\0') {
        while (*scan != '\0' && isspace((unsigned char)*scan)) {
            scan += 1;
        }
        if (*scan == '\0') {
            break;
        }
        char *start = scan;
        while (*scan != '\0' && !isspace((unsigned char)*scan)) {
            scan += 1;
        }
        if (*scan != '\0') {
            *scan = '\0';
            scan += 1;
        }
        if (count < cap) {
            tokens[count] = start;
        }
        count += 1;
    }
    return count;
}

int parse_int_arg(const char *text, long long low, long long high, long long *out)
{
    size_t len = strlen(text);
    if (len == 0 || len > 12) {
        return 0;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start == len) {
        return 0;
    }
    long long value = 0;
    size_t i = start;
    while (i < len) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        value = value * 10 + (long long)(text[i] - '0');
        i += 1;
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

bool valid_id(const char *text)
{
    size_t len = strlen(text);
    if (len < 1 || len > 12) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char c = text[i];
        bool letter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        bool digit = c >= '0' && c <= '9';
        if (!letter && !digit && c != '_' && c != '-') {
            return false;
        }
    }
    return true;
}

bool valid_name(const char *text)
{
    size_t len = strlen(text);
    if (len < 1 || len > 20) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char c = text[i];
        bool letter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        bool digit = c >= '0' && c <= '9';
        if (!letter && !digit && c != '_' && c != '.' && c != '-') {
            return false;
        }
    }
    return true;
}

int command_arity(const char *cmd, int *arity)
{
    static const char *names[10] = {
        "CREATE", "ADD", "DEL", "LIST", "RANGE",
        "STATS", "TREND", "FORECAST", "RANK", "UNDO"
    };
    static const int sizes[10] = {2, 3, 2, 0, 3, 1, 1, 2, 1, 0};
    for (int i = 0; i < 10; i += 1) {
        if (strcmp(cmd, names[i]) == 0) {
            *arity = sizes[i];
            return 1;
        }
    }
    return 0;
}

static void set_error(Request *req, const char *code)
{
    req->kind = REQ_ERROR;
    req->err = code;
}

int parse_line(const char *line, Request *req)
{
    req->kind = REQ_BLANK;
    req->err = NULL;
    req->label[0] = '\0';
    size_t len = strlen(line);
    char *work = (char *)malloc(len + 1);
    if (work == NULL) {
        set_error(req, "UNKNOWN");
        return req->kind;
    }
    memcpy(work, line, len + 1);
    char *tokens[8];
    int ntok = tokenize(work, tokens, 8);
    if (ntok == 0) {
        free(work);
        return req->kind;
    }
    int arity = 0;
    if (!command_arity(tokens[0], &arity)) {
        set_error(req, "UNKNOWN");
        free(work);
        return req->kind;
    }
    if (ntok - 1 != arity) {
        set_error(req, "SYNTAX");
        free(work);
        return req->kind;
    }
    req->kind = REQ_CALL;
    strncpy(req->cmd, tokens[0], sizeof(req->cmd) - 1);
    req->cmd[sizeof(req->cmd) - 1] = '\0';
    if (strcmp(req->cmd, "CREATE") == 0 || strcmp(req->cmd, "ADD") == 0 ||
        strcmp(req->cmd, "DEL") == 0 || strcmp(req->cmd, "RANGE") == 0 ||
        strcmp(req->cmd, "STATS") == 0 || strcmp(req->cmd, "TREND") == 0 ||
        strcmp(req->cmd, "FORECAST") == 0) {
        if (!valid_id(tokens[1])) {
            set_error(req, "ID");
            free(work);
            return req->kind;
        }
        strncpy(req->id, tokens[1], sizeof(req->id) - 1);
        req->id[sizeof(req->id) - 1] = '\0';
    }
    if (strcmp(req->cmd, "CREATE") == 0) {
        if (!valid_name(tokens[2])) {
            set_error(req, "ARGS");
        } else {
            strncpy(req->label, tokens[2], sizeof(req->label) - 1);
            req->label[sizeof(req->label) - 1] = '\0';
        }
    } else if (strcmp(req->cmd, "ADD") == 0) {
        if (!parse_int_arg(tokens[2], 0, 10000, &req->x) ||
            !parse_int_arg(tokens[3], -1000000, 1000000, &req->y)) {
            set_error(req, "ARGS");
        }
    } else if (strcmp(req->cmd, "DEL") == 0) {
        if (!parse_int_arg(tokens[2], 0, 10000, &req->x)) {
            set_error(req, "ARGS");
        }
    } else if (strcmp(req->cmd, "RANGE") == 0) {
        if (!parse_int_arg(tokens[2], 0, 10000, &req->lo) ||
            !parse_int_arg(tokens[3], 0, 10000, &req->hi)) {
            set_error(req, "ARGS");
        } else if (req->lo > req->hi) {
            set_error(req, "RANGE");
        }
    } else if (strcmp(req->cmd, "FORECAST") == 0) {
        if (!parse_int_arg(tokens[2], 1, 100, &req->steps)) {
            set_error(req, "ARGS");
        }
    } else if (strcmp(req->cmd, "RANK") == 0) {
        if (!parse_int_arg(tokens[1], 0, 100, &req->k)) {
            set_error(req, "ARGS");
        }
    }
    free(work);
    return req->kind;
}
