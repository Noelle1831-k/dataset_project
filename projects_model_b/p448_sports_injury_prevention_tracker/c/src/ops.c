#include "common.h"

static void print_error(const char *error) {
    printf("ERR %s\n", error);
}

static bool has_arg(const ParsedLine *parsed, const char *key) {
    for (int index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

bool ops_register(Registry *registry, const ParsedLine *parsed, const char *sport) {
    const char *allowed[] = {"id", "sport", "readiness", "name"};
    if (lex_unknown(parsed, allowed, 4) != NULL) {
        print_error("BAD_ARG");
        return false;
    }
    char athlete_id[TOKEN_LEN + 1];
    int64_t readiness = 0;
    const char *error = lex_token(parsed, "id", athlete_id);
    if (error == NULL) {
        error = lex_int(parsed, "readiness", 0, 100, true, &readiness);
    }
    if (error != NULL) {
        print_error(error);
        return false;
    }
    if (reg_athlete(registry, athlete_id) != NULL) {
        print_error("DUP_ID");
        return false;
    }
    char name[NAME_LEN + 1] = "";
    if (has_arg(parsed, "name")) {
        error = lex_token(parsed, "name", name);
        if (error != NULL) {
            print_error(error);
            return false;
        }
    }
    if (!reg_add_athlete_from(registry, athlete_id, sport, readiness, name)) {
        print_error("INTERNAL");
        return false;
    }
    printf("OK REGISTER athlete=%s sport=%s readiness=%" PRId64 "\n",
           athlete_id, sport, readiness);
    return true;
}

bool ops_log(Registry *registry, const ParsedLine *parsed) {
    const char *allowed[] = {"athlete", "injury", "severity", "days"};
    if (lex_unknown(parsed, allowed, 4) != NULL) {
        print_error("BAD_ARG");
        return false;
    }
    char athlete_id[TOKEN_LEN + 1];
    char injury[TOKEN_LEN + 1];
    int64_t severity = 0;
    int64_t days = 0;
    const char *error = lex_token(parsed, "athlete", athlete_id);
    if (error == NULL) {
        error = lex_token(parsed, "injury", injury);
    }
    if (error == NULL) {
        error = lex_int(parsed, "severity", 1, 5, true, &severity);
    }
    if (error == NULL) {
        error = lex_int(parsed, "days", 1, 365, true, &days);
    }
    if (error != NULL) {
        print_error(error);
        return false;
    }
    if (reg_athlete(registry, athlete_id) == NULL) {
        print_error("NOT_FOUND");
        return false;
    }
    Episode *episode = reg_add_episode(registry, athlete_id, injury, severity, days, 0);
    if (episode == NULL) {
        print_error("INTERNAL");
        return false;
    }
    printf("OK LOG episode=%s athlete=%s status=%s\n", episode->episode_id,
           athlete_id, dom_status_for(episode->progress));
    return true;
}

bool ops_update(Registry *registry, const ParsedLine *parsed) {
    const char *allowed[] = {"episode", "progress"};
    if (lex_unknown(parsed, allowed, 2) != NULL) {
        print_error("BAD_ARG");
        return false;
    }
    char episode_id[TOKEN_LEN + 1];
    int64_t progress = 0;
    const char *error = lex_token(parsed, "episode", episode_id);
    if (error == NULL) {
        error = lex_int(parsed, "progress", 0, 100, true, &progress);
    }
    if (error != NULL) {
        print_error(error);
        return false;
    }
    Episode *episode = reg_episode(registry, episode_id);
    if (episode == NULL) {
        print_error("NOT_FOUND");
        return false;
    }
    episode->progress = progress;
    printf("OK UPDATE episode=%s progress=%" PRId64 " status=%s\n",
           episode_id, progress, dom_status_for(progress));
    return true;
}

bool ops_plan(Registry *registry, const ParsedLine *parsed) {
    const char *allowed[] = {"athlete"};
    if (lex_unknown(parsed, allowed, 1) != NULL) {
        print_error("BAD_ARG");
        return false;
    }
    char athlete_id[TOKEN_LEN + 1];
    const char *error = lex_token(parsed, "athlete", athlete_id);
    if (error != NULL) {
        print_error(error);
        return false;
    }
    const Athlete *athlete = reg_athlete(registry, athlete_id);
    if (athlete == NULL) {
        print_error("NOT_FOUND");
        return false;
    }
    size_t count = 0;
    Episode *episodes = reg_episodes_for(registry, athlete_id, &count);
    int64_t score = dom_prevention_score(athlete, episodes, count);
    Summary summary;
    met_summarize(episodes, count, &summary);
    int64_t active = summary.open + summary.rehab;
    printf("OK PLAN athlete=%s score=%" PRId64 " open=%" PRId64
           " rehab=%" PRId64 " cleared=%" PRId64 " avg_severity=%" PRId64
           " median_days=%" PRId64 " advice=%s\n",
           athlete_id, score, summary.open, summary.rehab, summary.cleared,
           summary.avg_severity, summary.median_days,
           dom_advice_for(score, active));
    free(episodes);
    return true;
}
