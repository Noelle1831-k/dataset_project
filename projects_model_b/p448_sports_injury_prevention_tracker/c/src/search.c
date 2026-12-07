#include "common.h"

static const char *find_value(const ParsedLine *parsed, const char *key) {
    for (int index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            return parsed->args[index].value;
        }
    }
    return NULL;
}

static int compare_episodes(const void *left, const void *right) {
    const Episode *first = (const Episode *)left;
    const Episode *second = (const Episode *)right;
    if (first->severity != second->severity) {
        return first->severity > second->severity ? -1 : 1;
    }
    if (first->days != second->days) {
        return first->days > second->days ? -1 : 1;
    }
    return strcmp(first->episode_id, second->episode_id);
}

static bool known_sport(const char *sport) {
    static const char *sports[] = {"running", "soccer", "basketball",
                                   "swimming", "cycling", "tennis"};
    for (size_t index = 0; index < sizeof sports / sizeof sports[0]; ++index) {
        if (strcmp(sport, sports[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool srch_filter(const Registry *registry, const ParsedLine *parsed) {
    const char *allowed[] = {"sport", "status", "min_severity"};
    if (lex_unknown(parsed, allowed, 3) != NULL) {
        printf("ERR BAD_ARG\n");
        return false;
    }
    char sport[12];
    bool has_sport = find_value(parsed, "sport") != NULL;
    if (has_sport) {
        const char *error = lex_sport(parsed, sport);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return false;
        }
    }
    char status[12] = "";
    bool has_status = find_value(parsed, "status") != NULL;
    if (has_status) {
        const char *raw = find_value(parsed, "status");
        if (strlen(raw) >= sizeof status) {
            printf("ERR BAD_STATUS\n");
            return false;
        }
        snprintf(status, sizeof status, "%s", raw);
        for (size_t index = 0; status[index] != '\0'; ++index) {
            status[index] = (char)tolower((unsigned char)status[index]);
        }
        if (strcmp(status, "open") != 0 && strcmp(status, "rehab") != 0 &&
            strcmp(status, "cleared") != 0) {
            printf("ERR BAD_STATUS\n");
            return false;
        }
    }
    int64_t minimum = 1;
    const char *error = lex_int(parsed, "min_severity", 1, 5, false, &minimum);
    if (error != NULL) {
        printf("ERR %s\n", error);
        return false;
    }
    Episode *selected = NULL;
    size_t count = 0;
    if (registry->episode_count > 0) {
        selected = (Episode *)malloc(registry->episode_count * sizeof(Episode));
        if (selected == NULL) {
            printf("ERR INTERNAL\n");
            return false;
        }
    }
    for (size_t index = 0; index < registry->episode_count; ++index) {
        const Episode *episode = &registry->episodes[index];
        const Athlete *athlete = reg_athlete(registry, episode->athlete_id);
        if (athlete == NULL) {
            continue;
        }
        if (has_sport && strcmp(athlete->sport, sport) != 0) {
            continue;
        }
        if (has_status && strcmp(dom_status_for(episode->progress), status) != 0) {
            continue;
        }
        if (episode->severity < minimum) {
            continue;
        }
        selected[count] = *episode;
        count += 1;
    }
    if (count > 1) {
        qsort(selected, count, sizeof(Episode), compare_episodes);
    }
    printf("OK FILTER count=%zu\n", count);
    char buffer[512];
    for (size_t index = 0; index < count; ++index) {
        met_format_episode(&selected[index], buffer, sizeof buffer);
        printf("%s\n", buffer);
    }
    free(selected);
    return true;
}

typedef struct {
    Athlete athlete;
    int64_t score;
    Summary stats;
} RankRow;

static int compare_rows(const void *left, const void *right) {
    const RankRow *first = (const RankRow *)left;
    const RankRow *second = (const RankRow *)right;
    if (first->score != second->score) {
        return first->score > second->score ? -1 : 1;
    }
    return strcmp(first->athlete.athlete_id, second->athlete.athlete_id);
}

bool srch_leaderboard(const Registry *registry, const ParsedLine *parsed) {
    const char *allowed[] = {"top", "sport"};
    if (lex_unknown(parsed, allowed, 2) != NULL) {
        printf("ERR BAD_ARG\n");
        return false;
    }
    int64_t top = 0;
    const char *error = lex_int(parsed, "top", 1, 20, true, &top);
    if (error != NULL) {
        printf("ERR %s\n", error);
        return false;
    }
    char sport[12];
    bool has_sport = find_value(parsed, "sport") != NULL;
    if (has_sport) {
        error = lex_sport(parsed, sport);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return false;
        }
        if (!known_sport(sport)) {
            printf("ERR BAD_SPORT\n");
            return false;
        }
    }
    RankRow *rows = NULL;
    size_t count = 0;
    if (registry->athlete_count > 0) {
        rows = (RankRow *)malloc(registry->athlete_count * sizeof(RankRow));
        if (rows == NULL) {
            printf("ERR INTERNAL\n");
            return false;
        }
    }
    for (size_t index = 0; index < registry->athlete_count; ++index) {
        const Athlete *athlete = &registry->athletes[index];
        if (has_sport && strcmp(athlete->sport, sport) != 0) {
            continue;
        }
        size_t episode_count = 0;
        Episode *episodes = reg_episodes_for(registry, athlete->athlete_id, &episode_count);
        rows[count].athlete = *athlete;
        rows[count].score = dom_prevention_score(athlete, episodes, episode_count);
        met_summarize(episodes, episode_count, &rows[count].stats);
        count += 1;
        free(episodes);
    }
    if (count > 1) {
        qsort(rows, count, sizeof(RankRow), compare_rows);
    }
    size_t chosen = count < (size_t)top ? count : (size_t)top;
    printf("OK LEADERBOARD count=%zu\n", chosen);
    char buffer[256];
    for (size_t index = 0; index < chosen; ++index) {
        met_format_rank((int64_t)index + 1, rows[index].athlete.athlete_id,
                        rows[index].score, &rows[index].stats, buffer, sizeof buffer);
        printf("%s\n", buffer);
    }
    free(rows);
    return true;
}
