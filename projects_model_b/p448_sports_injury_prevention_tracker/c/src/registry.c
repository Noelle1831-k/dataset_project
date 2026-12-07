#include "common.h"

static bool ensure_athletes(Registry *registry) {
    if (registry->athlete_count < registry->athlete_cap) {
        return true;
    }
    size_t capacity = registry->athlete_cap == 0 ? 4 : registry->athlete_cap * 2;
    Athlete *grown = (Athlete *)realloc(registry->athletes, capacity * sizeof(Athlete));
    if (grown == NULL) {
        return false;
    }
    registry->athletes = grown;
    registry->athlete_cap = capacity;
    return true;
}

static bool ensure_episodes(Registry *registry) {
    if (registry->episode_count < registry->episode_cap) {
        return true;
    }
    size_t capacity = registry->episode_cap == 0 ? 4 : registry->episode_cap * 2;
    Episode *grown = (Episode *)realloc(registry->episodes, capacity * sizeof(Episode));
    if (grown == NULL) {
        return false;
    }
    registry->episodes = grown;
    registry->episode_cap = capacity;
    return true;
}

void reg_init(Registry *registry) {
    registry->athletes = NULL;
    registry->athlete_count = 0;
    registry->athlete_cap = 0;
    registry->episodes = NULL;
    registry->episode_count = 0;
    registry->episode_cap = 0;
    registry->next_episode = 1;
}

void reg_free(Registry *registry) {
    free(registry->athletes);
    free(registry->episodes);
    reg_init(registry);
}

bool reg_add_athlete_from(Registry *registry, const char *athlete_id, const char *sport,
                          int64_t readiness, const char *name) {
    if (!ensure_athletes(registry)) {
        return false;
    }
    Athlete *athlete = &registry->athletes[registry->athlete_count];
    snprintf(athlete->athlete_id, sizeof athlete->athlete_id, "%s", athlete_id);
    snprintf(athlete->sport, sizeof athlete->sport, "%s", sport);
    snprintf(athlete->name, sizeof athlete->name, "%s", name);
    athlete->readiness = readiness;
    registry->athlete_count += 1;
    return true;
}

Episode *reg_add_episode(Registry *registry, const char *athlete_id, const char *injury,
                         int64_t severity, int64_t days, int64_t progress) {
    if (!ensure_episodes(registry)) {
        return NULL;
    }
    Episode *episode = &registry->episodes[registry->episode_count];
    snprintf(episode->episode_id, sizeof episode->episode_id, "E%" PRId64,
             registry->next_episode);
    snprintf(episode->athlete_id, sizeof episode->athlete_id, "%s", athlete_id);
    snprintf(episode->injury, sizeof episode->injury, "%s", injury);
    episode->severity = severity;
    episode->days = days;
    episode->progress = progress;
    registry->next_episode += 1;
    registry->episode_count += 1;
    return episode;
}

const Athlete *reg_athlete(const Registry *registry, const char *athlete_id) {
    for (size_t index = 0; index < registry->athlete_count; ++index) {
        if (strcmp(registry->athletes[index].athlete_id, athlete_id) == 0) {
            return &registry->athletes[index];
        }
    }
    return NULL;
}

Episode *reg_episode(Registry *registry, const char *episode_id) {
    for (size_t index = 0; index < registry->episode_count; ++index) {
        if (strcmp(registry->episodes[index].episode_id, episode_id) == 0) {
            return &registry->episodes[index];
        }
    }
    return NULL;
}

Episode *reg_episodes_for(const Registry *registry, const char *athlete_id, size_t *count) {
    size_t matches = 0;
    for (size_t index = 0; index < registry->episode_count; ++index) {
        if (strcmp(registry->episodes[index].athlete_id, athlete_id) == 0) {
            matches += 1;
        }
    }
    *count = matches;
    if (matches == 0) {
        return NULL;
    }
    Episode *result = (Episode *)malloc(matches * sizeof(Episode));
    if (result == NULL) {
        *count = 0;
        return NULL;
    }
    size_t cursor = 0;
    for (size_t index = 0; index < registry->episode_count; ++index) {
        if (strcmp(registry->episodes[index].athlete_id, athlete_id) == 0) {
            result[cursor] = registry->episodes[index];
            cursor += 1;
        }
    }
    return result;
}

void reg_snapshot(const Registry *registry, Snapshot *out) {
    out->athlete_count = registry->athlete_count;
    out->episode_count = registry->episode_count;
    out->next_episode = registry->next_episode;
    out->athletes = NULL;
    out->episodes = NULL;
    if (out->athlete_count > 0) {
        out->athletes = (Athlete *)malloc(out->athlete_count * sizeof(Athlete));
        if (out->athletes != NULL) {
            memcpy(out->athletes, registry->athletes,
                   out->athlete_count * sizeof(Athlete));
        } else {
            out->athlete_count = 0;
        }
    }
    if (out->episode_count > 0) {
        out->episodes = (Episode *)malloc(out->episode_count * sizeof(Episode));
        if (out->episodes != NULL) {
            memcpy(out->episodes, registry->episodes,
                   out->episode_count * sizeof(Episode));
        } else {
            out->episode_count = 0;
        }
    }
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    free(registry->athletes);
    free(registry->episodes);
    registry->athletes = NULL;
    registry->episodes = NULL;
    registry->athlete_count = snapshot->athlete_count;
    registry->athlete_cap = snapshot->athlete_count;
    registry->episode_count = snapshot->episode_count;
    registry->episode_cap = snapshot->episode_count;
    registry->next_episode = snapshot->next_episode;
    if (snapshot->athlete_count > 0) {
        registry->athletes = (Athlete *)malloc(snapshot->athlete_count * sizeof(Athlete));
        if (registry->athletes != NULL) {
            memcpy(registry->athletes, snapshot->athletes,
                   snapshot->athlete_count * sizeof(Athlete));
        }
    }
    if (snapshot->episode_count > 0) {
        registry->episodes = (Episode *)malloc(snapshot->episode_count * sizeof(Episode));
        if (registry->episodes != NULL) {
            memcpy(registry->episodes, snapshot->episodes,
                   snapshot->episode_count * sizeof(Episode));
        }
    }
}

void snap_free(Snapshot *snapshot) {
    free(snapshot->athletes);
    free(snapshot->episodes);
    snapshot->athletes = NULL;
    snapshot->episodes = NULL;
    snapshot->athlete_count = 0;
    snapshot->episode_count = 0;
}
