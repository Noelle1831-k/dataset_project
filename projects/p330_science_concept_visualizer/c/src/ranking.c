#include "app.h"

#define OUT_MAX 16384

typedef struct {
    int score;
    char sid[ID_MAX_LEN + 1];
} RankRow;

static int score_of(const Store *store, const Scene *scene,
                    const char *primary) {
    if (strcmp(primary, "degree") == 0) {
        return store_degree(store, scene->sid);
    }
    if (strcmp(primary, "duration") == 0) {
        return scene->duration;
    }
    if (strcmp(primary, "layers") == 0) {
        return scene->layers;
    }
    return scene->complexity;
}

static bool primary_valid(const char *primary) {
    return strcmp(primary, "complexity") == 0 ||
           strcmp(primary, "duration") == 0 ||
           strcmp(primary, "layers") == 0 ||
           strcmp(primary, "degree") == 0;
}

char *rank_scenes(Store *store, char args[][TOKEN_MAX], int argc) {
    static char out[OUT_MAX];
    if (argc != 3) {
        return "ERR BAD_ARGS";
    }
    char domain[8];
    const char *domain_ptr = NULL;
    if (strcmp(args[0], "*") != 0) {
        if (!normalize_domain(args[0], domain)) {
            return "ERR BAD_DOMAIN";
        }
        domain_ptr = domain;
    }
    long long limit = 0;
    const char *err = NULL;
    if (!int_in_range(args[1], 1, 256, &limit, &err)) {
        snprintf(out, OUT_MAX, "ERR %s", err);
        return out;
    }
    if (!primary_valid(args[2])) {
        return "ERR BAD_FIELD";
    }
    RankRow rows[MAX_SCENES];
    int row_count = 0;
    int idx[MAX_SCENES];
    int total = store_collect_ids(store, idx);
    for (int i = 0; i < total; i++) {
        const Scene *scene = &store->scenes[idx[i]];
        if (domain_ptr != NULL &&
            strcmp(scene->domain, domain_ptr) != 0) {
            continue;
        }
        rows[row_count].score = score_of(store, scene, args[2]);
        strcpy(rows[row_count].sid, scene->sid);
        row_count++;
    }
    for (int i = 1; i < row_count; i++) {
        RankRow key = rows[i];
        int j = i - 1;
        while (j >= 0) {
            bool better = rows[j].score < key.score;
            bool tie = rows[j].score == key.score &&
                       strcmp(rows[j].sid, key.sid) > 0;
            if (!better && !tie) {
                break;
            }
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = key;
    }
    int take = (int)limit;
    if (take > row_count) {
        take = row_count;
    }
    size_t used = 0;
    if (take == 0) {
        return "OK RANK 0";
    }
    int wrote = snprintf(out, OUT_MAX, "OK RANK %d", take);
    used += (size_t)wrote;
    for (int i = 0; i < take; i++) {
        size_t room = OUT_MAX - used;
        wrote = snprintf(out + used, room, " %s:%d",
                         rows[i].sid, rows[i].score);
        if (wrote < 0) {
            break;
        }
        used += (size_t)wrote;
    }
    return out;
}
