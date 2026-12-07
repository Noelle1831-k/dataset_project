#include "app.h"

int query_classify(long long score) {
    if (score >= 100) {
        return 1;
    }
    if (score <= -100) {
        return -1;
    }
    return 0;
}

int query_direction(const char *text) {
    if (strcmp(text, "UP") == 0) {
        return 1;
    }
    if (strcmp(text, "DOWN") == 0) {
        return -1;
    }
    if (strcmp(text, "FLAT") == 0) {
        return 0;
    }
    if (strcmp(text, "ALL") == 0) {
        return 2;
    }
    return -2;
}

bool query_accepts(long long score, int direction) {
    if (direction == 2) {
        return true;
    }
    return query_classify(score) == direction;
}
