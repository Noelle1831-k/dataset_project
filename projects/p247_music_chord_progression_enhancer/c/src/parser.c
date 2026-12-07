/* Line token helpers: integers, ids, keys, modes and chord tokens. */

#include "app.h"

static const char *ROMANS[7] = {"I", "II", "III", "IV", "V", "VI", "VII"};
static const char *KEYS[12] = {"C", "Db", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"};
static const char *MODES[2] = {"major", "minor"};
static const char *EXTS[7] = {"", "7", "9", "6", "sus4", "dim", "aug"};
static const int EXT_ADD[7] = {0, 30, 55, 10, 20, 40, 50};
static const char *ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

int parse_int(const char *tok, int *out) {
    size_t i = 0;
    int neg = 0;
    long long val = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    if (tok[0] == '-') {
        neg = 1;
        i = 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        val = val * 10 + (long long)(ch - '0');
        if (val > 2000000000LL) {
            val = 2000000000LL;
        }
        i += 1;
    }
    *out = (int)(neg ? -val : val);
    return 1;
}

int valid_id(const char *tok) {
    size_t len;
    size_t i;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len < 1 || len > MAX_ID_LEN) {
        return 0;
    }
    for (i = 0; i < len; ++i) {
        if (strchr(ID_CHARS, tok[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}

int parse_key(const char *tok) {
    int i;
    if (tok == NULL) {
        return 0;
    }
    for (i = 0; i < 12; ++i) {
        if (strcmp(tok, KEYS[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int parse_mode(const char *tok) {
    int i;
    if (tok == NULL) {
        return 0;
    }
    for (i = 0; i < 2; ++i) {
        if (strcmp(tok, MODES[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

static void lower_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        dst[i] = (ch >= 'A' && ch <= 'Z') ? (char)(ch + 32) : ch;
        i += 1;
    }
    dst[i] = '\0';
}

int parse_chord(const char *tok, Chord *out) {
    char body[64];
    char low[8];
    int bass = 0;
    int deg = -1;
    int minor = 0;
    int ext = -1;
    size_t rlen = 0;
    const char *slash;
    int k;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    slash = strchr(tok, '/');
    if (slash != NULL) {
        size_t n = (size_t)(slash - tok);
        if (n >= sizeof(body)) {
            return 0;
        }
        memcpy(body, tok, n);
        body[n] = '\0';
        if (!parse_int(slash + 1, &bass)) {
            return 0;
        }
        if (bass < 1 || bass > BASS_MAX) {
            return 0;
        }
    } else {
        if (strlen(tok) >= sizeof(body)) {
            return 0;
        }
        strcpy(body, tok);
    }
    for (k = 6; k >= 0; --k) {
        size_t n = strlen(ROMANS[k]);
        if (strncmp(body, ROMANS[k], n) == 0) {
            deg = k;
            minor = 0;
            rlen = n;
            break;
        }
        lower_copy(ROMANS[k], low, sizeof(low));
        if (strncmp(body, low, n) == 0) {
            deg = k;
            minor = 1;
            rlen = n;
            break;
        }
    }
    if (deg < 0) {
        return 0;
    }
    for (k = 0; k < 7; ++k) {
        if (strcmp(body + rlen, EXTS[k]) == 0) {
            ext = k;
            break;
        }
    }
    if (ext < 0) {
        return 0;
    }
    if (ext == 5) {
        minor = 1;
    }
    out->deg = deg;
    out->minor = minor;
    out->ext = ext;
    out->bass = bass;
    return 1;
}

int ext_weight(int ext) {
    if (ext < 0 || ext > 6) {
        return 0;
    }
    return EXT_ADD[ext];
}

void render_chord(const Chord *ch, char *buf, size_t cap) {
    const char *roman = ROMANS[ch->deg];
    size_t used = 0;
    size_t i;
    if (ch->minor) {
        for (i = 0; i < strlen(roman) && used + 1 < cap; ++i) {
            char ch2 = roman[i];
            buf[used] = (ch2 >= 'A' && ch2 <= 'Z') ? (char)(ch2 + 32) : ch2;
            used += 1;
        }
    } else {
        for (i = 0; i < strlen(roman) && used + 1 < cap; ++i) {
            buf[used] = roman[i];
            used += 1;
        }
    }
    for (i = 0; i < strlen(EXTS[ch->ext]) && used + 1 < cap; ++i) {
        buf[used] = EXTS[ch->ext][i];
        used += 1;
    }
    if (ch->bass > 0 && used + 2 < cap) {
        buf[used] = '/';
        buf[used + 1] = (char)('0' + ch->bass);
        used += 2;
    }
    buf[used] = '\0';
}

int split_chords(const char *tok, Chord *out, int cap, int *count) {
    const char *p;
    *count = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    p = tok;
    while (true) {
        const char *comma = strchr(p, ',');
        size_t len = comma == NULL ? strlen(p) : (size_t)(comma - p);
        char part[64];
        if (len >= sizeof(part)) {
            return 0;
        }
        memcpy(part, p, len);
        part[len] = '\0';
        if (*count >= cap) {
            return 0;
        }
        if (!parse_chord(part, &out[*count])) {
            return 0;
        }
        *count += 1;
        if (comma == NULL) {
            break;
        }
        p = comma + 1;
    }
    return 1;
}
