#include "common.h"

static int64_t median_conf(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t *ordered = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    for (int i = 1; i < count; i++) {
        int64_t key = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > key) {
            ordered[j + 1] = ordered[j];
            j--;
        }
        ordered[j + 1] = key;
    }
    int64_t result = ordered[count / 2];
    if (count % 2 == 0) {
        result = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
    free(ordered);
    return result;
}

static int64_t percentile90_conf(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t *ordered = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    for (int i = 1; i < count; i++) {
        int64_t key = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > key) {
            ordered[j + 1] = ordered[j];
            j--;
        }
        ordered[j + 1] = key;
    }
    int index = (9 * count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > count - 1) {
        index = count - 1;
    }
    int64_t result = ordered[index];
    free(ordered);
    return result;
}

static int habitat_index(const char *habitat) {
    static const char *const NAMES[] = {
        "desert", "forest", "grassland", "pond", "reef", "tundra"
    };
    for (int i = 0; i < 6; i++) {
        if (strcmp(habitat, NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

void met_summarize(const Registry *registry, const Observation **items,
                   int count, Summary *out) {
    memset(out, 0, sizeof(*out));
    out->observations = count;
    lex_copy(out->top_habitat, sizeof(out->top_habitat), "none");
    if (count <= 0) {
        return;
    }
    bool *seen = (bool *)calloc(MAX_SPECIES, sizeof(bool));
    int64_t *confs = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    int64_t habitat_counts[6] = {0, 0, 0, 0, 0, 0};
    int64_t conf_sum = 0;
    for (int i = 0; i < count; i++) {
        const Observation *observation = items[i];
        out->units += observation->count;
        out->points += observation->points;
        conf_sum += observation->conf;
        confs[i] = observation->conf;
        int species_slot = reg_species_index(registry, observation->sid);
        const Species *species = reg_species_at(registry, species_slot);
        if (species == NULL) {
            continue;
        }
        if (seen != NULL) {
            seen[species_slot] = true;
        }
        if (species->rarity >= 4) {
            out->rare_obs++;
        }
        int h = habitat_index(species->habitat);
        if (h >= 0) {
            habitat_counts[h]++;
        }
    }
    if (seen != NULL) {
        for (int i = 0; i < MAX_SPECIES; i++) {
            if (seen[i]) {
                out->species++;
            }
        }
        free(seen);
    }
    out->mean_conf_bp = (conf_sum * 100) / count;
    out->median_conf = median_conf(confs, count);
    out->p90_conf = percentile90_conf(confs, count);
    free(confs);
    static const char *const NAMES[] = {
        "desert", "forest", "grassland", "pond", "reef", "tundra"
    };
    int64_t best = 0;
    for (int i = 0; i < 6; i++) {
        if (habitat_counts[i] > best) {
            best = habitat_counts[i];
            lex_copy(out->top_habitat, sizeof(out->top_habitat), NAMES[i]);
        }
    }
}

void met_render_report(const Summary *summary, char *buffer, size_t capacity) {
    snprintf(buffer, capacity,
             "OK REPORT species=%" PRId64 " observations=%" PRId64
             " units=%" PRId64 " points=%" PRId64
             " mean_conf_bp=%" PRId64 " median_conf=%" PRId64
             " p90_conf=%" PRId64 " rare_obs=%" PRId64
             " top_habitat=%s",
             summary->species, summary->observations, summary->units,
             summary->points, summary->mean_conf_bp, summary->median_conf,
             summary->p90_conf, summary->rare_obs, summary->top_habitat);
}

const char *status_name(StatusCode status) {
    if (status == ST_OK) {
        return "OK";
    }
    if (status == ST_BAD_ARG) {
        return "BAD_ARG";
    }
    if (status == ST_NOT_FOUND) {
        return "NOTFOUND";
    }
    if (status == ST_EMPTY) {
        return "EMPTY";
    }
    if (status == ST_DUP) {
        return "DUP";
    }
    if (status == ST_RANGE) {
        return "RANGE";
    }
    if (status == ST_LIMIT) {
        return "LIMIT";
    }
    if (status == ST_SYNTAX) {
        return "SYNTAX";
    }
    return "UNKNOWN_CMD";
}
