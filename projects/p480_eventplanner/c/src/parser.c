#include "app.h"

#include <ctype.h>

static const char *CATEGORY_LIST[4] = {"caterer", "photographer", "decorator", "entertainment"};
static const char *TYPE_LIST[3] = {"wedding", "conference", "party"};

int tokenize(char *line, char *toks[], int max_toks) {
    int count = 0;
    char *tok = strtok(line, " \t\r\n");
    while (tok != NULL) {
        if (count < max_toks) {
            toks[count] = tok;
        }
        count += 1;
        tok = strtok(NULL, " \t\r\n");
    }
    if (count > max_toks) {
        return max_toks + 1;
    }
    return count;
}

bool parse_int(const char *tok, int low, int high, int *out) {
    long long value = 0;
    size_t start = 0;
    size_t i = 0;
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (tok[start] == '\0') {
        return false;
    }
    for (i = start; tok[i] != '\0'; i += 1) {
        if (!isdigit((unsigned char)tok[i])) {
            return false;
        }
        value = value * 10 + (tok[i] - '0');
        if (value > 1000000000LL) {
            value = 1000000000LL;
        }
    }
    if (tok[0] == '-') {
        value = -value;
    }
    if (value < (long long)low || value > (long long)high) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_category(const char *tok, char *out) {
    int i = 0;
    for (i = 0; i < 4; i += 1) {
        if (strcmp(tok, CATEGORY_LIST[i]) == 0) {
            strcpy(out, tok);
            return true;
        }
    }
    return false;
}

bool parse_name(const char *tok, char *out) {
    size_t i = 0;
    size_t len = strlen(tok);
    if (len == 0 || len > 24) {
        return false;
    }
    for (i = 0; i < len; i += 1) {
        if ((unsigned char)tok[i] >= 128) {
            return false;
        }
        if (!isalnum((unsigned char)tok[i]) && tok[i] != '_' && tok[i] != '-') {
            return false;
        }
    }
    strcpy(out, tok);
    return true;
}

bool parse_tags(const char *tok, char *out) {
    size_t i = 0;
    size_t len = strlen(tok);
    if (len == 0 || len > 24) {
        return false;
    }
    for (i = 0; i < len; i += 1) {
        if ((unsigned char)tok[i] >= 128) {
            return false;
        }
    }
    strcpy(out, tok);
    return true;
}

bool parse_event_type(const char *tok, char *out) {
    int i = 0;
    for (i = 0; i < 3; i += 1) {
        if (strcmp(tok, TYPE_LIST[i]) == 0) {
            strcpy(out, tok);
            return true;
        }
    }
    return false;
}

bool parse_requirements(const char *tok, Event *event) {
    size_t i = 0;
    size_t plen = 0;
    char part[32];
    event->req_count = 0;
    if (tok[0] == '\0') {
        return false;
    }
    if (strcmp(tok, "-") == 0) {
        return true;
    }
    if (strlen(tok) > 100) {
        return false;
    }
    for (i = 0; i <= strlen(tok); i += 1) {
        if (i == strlen(tok) || tok[i] == ',') {
            int known = 0;
            int j = 0;
            part[plen] = '\0';
            if (plen == 0) {
                return false;
            }
            for (j = 0; j < 4; j += 1) {
                if (strcmp(part, CATEGORY_LIST[j]) == 0) {
                    known = 1;
                }
            }
            if (!known) {
                return false;
            }
            for (j = 0; j < event->req_count; j += 1) {
                if (strcmp(part, event->reqs[j]) == 0) {
                    return false;
                }
            }
            if (event->req_count >= MAX_REQS) {
                return false;
            }
            strcpy(event->reqs[event->req_count], part);
            event->req_count += 1;
            plen = 0;
            continue;
        }
        if (plen + 1 >= sizeof(part)) {
            return false;
        }
        part[plen] = tok[i];
        plen += 1;
    }
    if (event->req_count == 0) {
        return false;
    }
    for (i = 0; i < (size_t)event->req_count; i += 1) {
        size_t j = i + 1;
        for (; j < (size_t)event->req_count; j += 1) {
            if (strcmp(event->reqs[i], event->reqs[j]) > 0) {
                char tmp[16];
                strcpy(tmp, event->reqs[i]);
                strcpy(event->reqs[i], event->reqs[j]);
                strcpy(event->reqs[j], tmp);
            }
        }
    }
    return true;
}
