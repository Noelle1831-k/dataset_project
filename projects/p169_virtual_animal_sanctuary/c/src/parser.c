#include "app.h"

static const char *SPECIES[] = {"deer", "fox", "owl", "otter", "bear", "heron"};

void buf_reset(char *out) {
    out[0] = '\0';
}

void buf_add(char *out, size_t cap, const char *text) {
    size_t used = strlen(out);
    if (used >= cap - 1) {
        return;
    }
    size_t room = cap - 1 - used;
    size_t need = strlen(text);
    if (need > room) {
        need = room;
    }
    memcpy(out + used, text, need);
    out[used + need] = '\0';
}

void buf_add_int(char *out, size_t cap, int value) {
    char temp[32];
    snprintf(temp, sizeof(temp), "%d", value);
    buf_add(out, cap, temp);
}

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    size_t length = 0;
    char current[MAX_TOKEN];
    for (size_t i = 0; i < strlen(line); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (length > 0 && count < max_tokens) {
                current[length] = '\0';
                strcpy(tokens[count], current);
                count += 1;
                length = 0;
            }
        } else if (length < MAX_TOKEN - 1) {
            current[length] = ch;
            length += 1;
        }
    }
    if (length > 0 && count < max_tokens) {
        current[length] = '\0';
        strcpy(tokens[count], current);
        count += 1;
    }
    return count;
}

int parse_int(const char *token, int *value) {
    size_t index = 0;
    int sign = 1;
    int digits = 0;
    int result = 0;
    if (token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        sign = token[0] == '-' ? -1 : 1;
        index = 1;
        if (token[index] == '\0') {
            return 0;
        }
    }
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        result = result * 10 + (ch - '0');
        digits += 1;
        if (result > 1000000) {
            return 0;
        }
        index += 1;
    }
    if (digits == 0) {
        return 0;
    }
    *value = sign * result;
    return 1;
}

int parse_range(const char *token, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_int(token, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return 0;
    }
    if (!((token[0] >= 'a' && token[0] <= 'z') ||
          (token[0] >= 'A' && token[0] <= 'Z'))) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
              (ch >= '0' && ch <= '9') || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

int species_count(void) {
    return 6;
}

const char *species_name(int index) {
    if (index < 0 || index >= 6) {
        return "";
    }
    return SPECIES[index];
}

int parse_species(const char *token) {
    for (int i = 0; i < 6; i += 1) {
        if (strcmp(token, SPECIES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int parse_zone(const char *token) {
    if (strlen(token) != 1) {
        return -1;
    }
    if (token[0] < 'A' || token[0] > 'D') {
        return -1;
    }
    return token[0] - 'A';
}
