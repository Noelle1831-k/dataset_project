#include "app.h"

void cam_line(const Camera *cam, char *buffer, size_t cap) {
    snprintf(buffer, cap, "CAM %s %s %d %d %d %d %s %d %d",
             cam->cid, cam->zone, cam->tier, cam->bitrate, cam->retention,
             cam->active, cam_state(cam), cam->alerts, cam->warns);
}

static int compare_cid(const void *left, const void *right) {
    const Camera *a = (const Camera *)left;
    const Camera *b = (const Camera *)right;
    return strcmp(a->cid, b->cid);
}

int ordered_cams(State *state, Camera *out) {
    int n = state->cam_count;
    for (int i = 0; i < n; i += 1) {
        out[i] = state->cams[i];
    }
    qsort(out, (size_t)n, sizeof(Camera), compare_cid);
    return n;
}

static void query_id(State *state, const char *text, Result *out) {
    if (!is_valid_id(text)) {
        result_add(out, "ERR BAD_ID");
        return;
    }
    Camera *cam = state_find(state, text);
    if (cam == NULL) {
        result_add(out, "ERR NO_ID");
        return;
    }
    char line[RESULT_WIDTH];
    cam_line(cam, line, sizeof(line));
    result_add(out, "%s", line);
}

static void query_zone(State *state, const char *text, Result *out) {
    if (!is_valid_id(text)) {
        result_add(out, "ERR BAD_ID");
        return;
    }
    Camera ordered[MAX_CAMS];
    int n = ordered_cams(state, ordered);
    int seen = 0;
    for (int i = 0; i < n; i += 1) {
        if (strcmp(ordered[i].zone, text) != 0) {
            continue;
        }
        char line[RESULT_WIDTH];
        cam_line(&ordered[i], line, sizeof(line));
        result_add(out, "%s", line);
        seen += 1;
    }
    if (seen == 0) {
        result_add(out, "NONE");
    }
}

static void query_tier(State *state, const char *text, Result *out) {
    Bounded parsed = parse_bounded(text, 1, 5);
    if (!parsed.ok) {
        result_add(out, "%s", parsed.code);
        return;
    }
    Camera ordered[MAX_CAMS];
    int n = ordered_cams(state, ordered);
    int seen = 0;
    for (int i = 0; i < n; i += 1) {
        if (ordered[i].tier != parsed.value) {
            continue;
        }
        char line[RESULT_WIDTH];
        cam_line(&ordered[i], line, sizeof(line));
        result_add(out, "%s", line);
        seen += 1;
    }
    if (seen == 0) {
        result_add(out, "NONE");
    }
}

static void query_state(State *state, const char *text, Result *out) {
    if (strcmp(text, "ALERT") != 0 && strcmp(text, "WARN") != 0
        && strcmp(text, "OK") != 0) {
        result_add(out, "ERR BAD_SUB");
        return;
    }
    Camera ordered[MAX_CAMS];
    int n = ordered_cams(state, ordered);
    int seen = 0;
    for (int i = 0; i < n; i += 1) {
        if (strcmp(cam_state(&ordered[i]), text) != 0) {
            continue;
        }
        char line[RESULT_WIDTH];
        cam_line(&ordered[i], line, sizeof(line));
        result_add(out, "%s", line);
        seen += 1;
    }
    if (seen == 0) {
        result_add(out, "NONE");
    }
}

void do_query(State *state, const TokenList *tokens, Result *out) {
    if (tokens->count < 2) {
        result_add(out, "ERR ARG_COUNT");
        return;
    }
    const char *sub = tokens->items[1];
    if (strcmp(sub, "ID") != 0 && strcmp(sub, "ZONE") != 0
        && strcmp(sub, "TIER") != 0 && strcmp(sub, "STATE") != 0) {
        result_add(out, "ERR BAD_SUB");
        return;
    }
    if (tokens->count != 3) {
        result_add(out, "ERR ARG_COUNT");
        return;
    }
    if (strcmp(sub, "ID") == 0) {
        query_id(state, tokens->items[2], out);
    } else if (strcmp(sub, "ZONE") == 0) {
        query_zone(state, tokens->items[2], out);
    } else if (strcmp(sub, "TIER") == 0) {
        query_tier(state, tokens->items[2], out);
    } else {
        query_state(state, tokens->items[2], out);
    }
}
