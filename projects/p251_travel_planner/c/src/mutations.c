#include "app.h"

static const long long DIST_MIN = 1;
static const long long DIST_MAX = 100000;
static const long long COST_MIN = 0;
static const long long COST_MAX = 100000000;
static const long long MINS_MIN = 1;
static const long long MINS_MAX = 1000000;
static const long long TRAFFIC_MIN = 0;
static const long long TRAFFIC_MAX = 10000;

static void fail(const char *code) {
    printf("%s\n", code);
}

static const char *check_int(const char *token, long long low, long long high,
                             long long *out) {
    long long value = 0;
    if (!parse_int(token, &value)) {
        return "ERR SYNTAX";
    }
    if (value < low || value > high) {
        return "ERR RANGE";
    }
    *out = value;
    return NULL;
}

void cmd_add(Store *store, char tokens[][TOKEN_MAX], int argc) {
    if (argc != 8) {
        fail("ERR ARGS");
        return;
    }
    const char *leg_id = tokens[0];
    const char *src = tokens[1];
    const char *dst = tokens[2];
    if (!valid_name(leg_id) || !valid_name(src) || !valid_name(dst)) {
        fail("ERR SYNTAX");
        return;
    }
    if (!parse_mode(tokens[3])) {
        fail("ERR SYNTAX");
        return;
    }
    if (strcmp(src, dst) == 0) {
        fail("ERR RANGE");
        return;
    }
    long long dist = 0;
    long long cost = 0;
    long long mins = 0;
    long long traffic = 0;
    const char *code = check_int(tokens[4], DIST_MIN, DIST_MAX, &dist);
    if (code == NULL) {
        code = check_int(tokens[5], COST_MIN, COST_MAX, &cost);
    }
    if (code == NULL) {
        code = check_int(tokens[6], MINS_MIN, MINS_MAX, &mins);
    }
    if (code == NULL) {
        code = check_int(tokens[7], TRAFFIC_MIN, TRAFFIC_MAX, &traffic);
    }
    if (code != NULL) {
        fail(code);
        return;
    }
    if (store_has(store, leg_id)) {
        fail("ERR DUP_ID");
        return;
    }
    Leg leg;
    memset(&leg, 0, sizeof(leg));
    copy_text(leg.id, sizeof(leg.id), leg_id);
    copy_text(leg.src, sizeof(leg.src), src);
    copy_text(leg.dst, sizeof(leg.dst), dst);
    copy_text(leg.mode, sizeof(leg.mode), tokens[3]);
    leg.dist = (int)dist;
    leg.cost = (int)cost;
    leg.mins = (int)mins;
    leg.traffic = (int)traffic;
    if (!store_put(store, &leg)) {
        fail("ERR STATE");
        return;
    }
    record_mutation(store, "ADD", NULL, &leg);
    printf("OK ADD %s\n", leg_id);
}

void cmd_update(Store *store, char tokens[][TOKEN_MAX], int argc) {
    if (argc != 3) {
        fail("ERR ARGS");
        return;
    }
    const char *leg_id = tokens[0];
    const char *field = tokens[1];
    const char *token = tokens[2];
    if (!valid_name(leg_id)) {
        fail("ERR SYNTAX");
        return;
    }
    if (strcmp(field, "MODE") != 0 && strcmp(field, "DIST") != 0 &&
        strcmp(field, "COST") != 0 && strcmp(field, "MINS") != 0 &&
        strcmp(field, "TRAFFIC") != 0) {
        fail("ERR FIELD");
        return;
    }
    Leg *found = store_get(store, leg_id);
    if (found == NULL) {
        fail("ERR NOT_FOUND");
        return;
    }
    Leg current = *found;
    Leg updated = current;
    if (strcmp(field, "MODE") == 0) {
        if (!parse_mode(token)) {
            fail("ERR SYNTAX");
            return;
        }
        copy_text(updated.mode, sizeof(updated.mode), token);
    } else {
        long long low = DIST_MIN;
        long long high = DIST_MAX;
        if (strcmp(field, "COST") == 0) {
            low = COST_MIN;
            high = COST_MAX;
        } else if (strcmp(field, "MINS") == 0) {
            low = MINS_MIN;
            high = MINS_MAX;
        } else if (strcmp(field, "TRAFFIC") == 0) {
            low = TRAFFIC_MIN;
            high = TRAFFIC_MAX;
        }
        long long value = 0;
        const char *code = check_int(token, low, high, &value);
        if (code != NULL) {
            fail(code);
            return;
        }
        if (strcmp(field, "DIST") == 0) {
            updated.dist = (int)value;
        } else if (strcmp(field, "COST") == 0) {
            updated.cost = (int)value;
        } else if (strcmp(field, "MINS") == 0) {
            updated.mins = (int)value;
        } else {
            updated.traffic = (int)value;
        }
    }
    store_put(store, &updated);
    record_mutation(store, "UPD", &current, &updated);
    printf("OK UPD %s\n", leg_id);
}

void cmd_delete(Store *store, char tokens[][TOKEN_MAX], int argc) {
    if (argc != 1) {
        fail("ERR ARGS");
        return;
    }
    const char *leg_id = tokens[0];
    if (!valid_name(leg_id)) {
        fail("ERR SYNTAX");
        return;
    }
    Leg *found = store_get(store, leg_id);
    if (found == NULL) {
        fail("ERR NOT_FOUND");
        return;
    }
    Leg current = *found;
    store_drop(store, leg_id);
    record_mutation(store, "DEL", &current, NULL);
    printf("OK DEL %s\n", leg_id);
}
