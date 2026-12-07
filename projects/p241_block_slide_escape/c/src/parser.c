#include "app.h"

static void upper_copy(const char *src, char *dst, size_t size)
{
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < size) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

int split_line(const char *line, char parts[][TOKEN_LEN], int max_parts)
{
    const char *cursor = line;
    int count = 0;
    while (*cursor != '\0' && count < max_parts) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int len = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (len < TOKEN_LEN - 1) {
                parts[count][len] = *cursor;
                len += 1;
            }
            cursor += 1;
        }
        parts[count][len] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *text, int low, int high, int *value)
{
    long number = 0;
    char *end = NULL;
    if (text == NULL || *text == '\0') {
        return false;
    }
    errno = 0;
    number = strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') {
        return false;
    }
    if (number < low || number > high) {
        return false;
    }
    *value = (int)number;
    return true;
}

bool parse_id(const char *text, char out[ID_LEN])
{
    size_t len = strlen(text);
    if (len == 0 || len >= ID_LEN) {
        return false;
    }
    size_t i = 0;
    while (i < len) {
        char ch = text[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
        i += 1;
    }
    memcpy(out, text, len + 1);
    return true;
}

bool parse_dir(const char *text, int *dr, int *dc, char name[4])
{
    char key[4];
    upper_copy(text, key, sizeof(key));
    if (strcmp(key, "U") == 0) {
        *dr = -1;
        *dc = 0;
    } else if (strcmp(key, "D") == 0) {
        *dr = 1;
        *dc = 0;
    } else if (strcmp(key, "L") == 0) {
        *dr = 0;
        *dc = -1;
    } else if (strcmp(key, "R") == 0) {
        *dr = 0;
        *dc = 1;
    } else {
        return false;
    }
    memcpy(name, key, 4);
    return true;
}

static bool route_block(char parts[][TOKEN_LEN], int count, Parsed *out)
{
    char action[16];
    upper_copy(parts[1], action, sizeof(action));
    if (strcmp(action, "ADD") == 0 && count == 7) {
        int nums[4];
        if (!parse_id(parts[2], out->id)) {
            return false;
        }
        for (int i = 0; i < 4; i += 1) {
            if (!parse_int(parts[3 + i], 0, 64, &nums[i])) {
                return false;
            }
        }
        strcpy(out->command, "BLOCK");
        strcpy(out->action, "ADD");
        for (int i = 0; i < 4; i += 1) {
            out->i[i] = nums[i];
        }
        return true;
    }
    if (strcmp(action, "DEL") == 0 && count == 3) {
        if (!parse_id(parts[2], out->id)) {
            return false;
        }
        strcpy(out->command, "BLOCK");
        strcpy(out->action, "DEL");
        return true;
    }
    if (strcmp(action, "MOVE") == 0 && count == 5) {
        int dr = 0;
        int dc = 0;
        int steps = 0;
        if (!parse_id(parts[2], out->id)) {
            return false;
        }
        if (!parse_dir(parts[3], &dr, &dc, out->direction)) {
            return false;
        }
        if (!parse_int(parts[4], 1, 9, &steps)) {
            return false;
        }
        strcpy(out->command, "BLOCK");
        strcpy(out->action, "MOVE");
        out->i[0] = dr;
        out->i[1] = dc;
        out->i[2] = steps;
        return true;
    }
    return false;
}

static bool route_state(char parts[][TOKEN_LEN], int count, Parsed *out)
{
    strcpy(out->command, "STATE");
    if (count == 1) {
        strcpy(out->action, "ALL");
        return true;
    }
    char kind[16];
    upper_copy(parts[1], kind, sizeof(kind));
    if (count == 3 && strcmp(kind, "BLOCK") == 0) {
        if (!parse_id(parts[2], out->id)) {
            return false;
        }
        strcpy(out->action, "BLOCK");
        return true;
    }
    if (count == 4 && strcmp(kind, "CELL") == 0) {
        if (!parse_int(parts[2], 0, 64, &out->i[0])) {
            return false;
        }
        if (!parse_int(parts[3], 0, 64, &out->i[1])) {
            return false;
        }
        strcpy(out->action, "CELL");
        return true;
    }
    return false;
}

bool route_line(char parts[][TOKEN_LEN], int count, Parsed *out)
{
    char name[16];
    memset(out, 0, sizeof(*out));
    if (count <= 0) {
        return false;
    }
    upper_copy(parts[0], name, sizeof(name));
    if (strcmp(name, "QUIT") == 0 && count == 1) {
        strcpy(out->command, "QUIT");
        return true;
    }
    if (strcmp(name, "INIT") == 0 && count == 2) {
        if (!parse_int(parts[1], 1, 3, &out->i[0])) {
            return false;
        }
        strcpy(out->command, "INIT");
        return true;
    }
    if (strcmp(name, "BLOCK") == 0) {
        return route_block(parts, count, out);
    }
    if (strcmp(name, "MOVE") == 0 && count == 2) {
        if (!parse_dir(parts[1], &out->i[0], &out->i[1], out->direction)) {
            return false;
        }
        strcpy(out->command, "MOVE");
        return true;
    }
    if (strcmp(name, "UNDO") == 0 && count == 2) {
        if (!parse_int(parts[1], 1, 999, &out->i[0])) {
            return false;
        }
        strcpy(out->command, "UNDO");
        return true;
    }
    if (strcmp(name, "STATE") == 0) {
        return route_state(parts, count, out);
    }
    if (strcmp(name, "STATS") == 0 && count == 1) {
        strcpy(out->command, "STATS");
        return true;
    }
    if (strcmp(name, "RANK") == 0) {
        out->i[0] = 5;
        if (count == 2 && !parse_int(parts[1], 1, 50, &out->i[0])) {
            return false;
        }
        if (count > 2) {
            return false;
        }
        strcpy(out->command, "RANK");
        return true;
    }
    return false;
}
