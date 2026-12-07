#include "common.h"

typedef struct {
    int sort_score;
    const char *ex_id;
    const Exercise *exercise;
} PlanCandidate;

static int plan_candidate_cmp(const void *left, const void *right) {
    const PlanCandidate *a = (const PlanCandidate *)left;
    const PlanCandidate *b = (const PlanCandidate *)right;
    if (a->sort_score != b->sort_score) {
        return a->sort_score - b->sort_score;
    }
    return strcmp(a->ex_id, b->ex_id);
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_register(OperationEngine *engine, const char *uid_token,
                        const char *goal_token, const char *level_token,
                        const char *equip_token, Response *response) {
    StatusCode status = lex_uid(uid_token);
    if (status != ST_OK) {
        return status;
    }
    int64_t level = 0;
    int64_t equipment = 0;
    status = lex_int(level_token, &level);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(equip_token, &equipment);
    if (status != ST_OK) {
        return status;
    }
    User user;
    status = dom_build_user(uid_token, goal_token, level, equipment, &user);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(&engine->registry, &user);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->journal, "REGISTER", uid_token, NULL);
    char line[MAX_LINE_BYTES];
    snprintf(line, sizeof(line), "OK REGISTER %s", uid_token);
    resp_add(response, line);
    return ST_OK;
}

StatusCode ops_log(OperationEngine *engine, const char *uid_token,
                   const char *ex_token, const char *minute_token,
                   const char *rpe_token, Response *response) {
    StatusCode status = lex_uid(uid_token);
    if (status != ST_OK) {
        return status;
    }
    User *user = reg_find(&engine->registry, uid_token);
    if (user == NULL) {
        return ST_NOT_FOUND;
    }
    char ex_id[16];
    lex_upper(ex_token, ex_id, sizeof(ex_id));
    const Exercise *exercise = dom_find_exercise(ex_id);
    if (exercise == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t minutes = 0;
    int64_t rpe = 0;
    status = lex_int(minute_token, &minutes);
    if (status != ST_OK) {
        return status;
    }
    if (minutes < 1 || minutes > 180) {
        return ST_DOMAIN;
    }
    status = lex_int(rpe_token, &rpe);
    if (status != ST_OK) {
        return status;
    }
    if (rpe < 1 || rpe > 10) {
        return ST_DOMAIN;
    }
    if (user->entry_count >= MAX_USER_ENTRIES) {
        return ST_EMPTY;
    }
    int64_t load = dom_load_for(exercise, minutes, rpe);
    jrn_record(&engine->journal, "LOG", uid_token, user);
    user->total_load += load;
    user->sessions++;
    WorkoutEntry *entry = &user->entries[user->entry_count];
    snprintf(entry->ex_id, sizeof(entry->ex_id), "%s", ex_id);
    entry->minutes = minutes;
    entry->rpe = rpe;
    entry->load = load;
    snprintf(entry->muscle, sizeof(entry->muscle), "%s", exercise->muscle);
    user->entry_count++;
    char line[MAX_LINE_BYTES];
    snprintf(line, sizeof(line), "OK LOG %s %" PRId64, uid_token, load);
    resp_add(response, line);
    if (load >= ALERT_LOAD) {
        snprintf(line, sizeof(line), "ALERT HIGH_LOAD %s %" PRId64, uid_token, load);
        resp_add(response, line);
    }
    return ST_OK;
}

StatusCode ops_plan(OperationEngine *engine, const char *uid_token,
                    Response *response) {
    StatusCode status = lex_uid(uid_token);
    if (status != ST_OK) {
        return status;
    }
    User *user = reg_find(&engine->registry, uid_token);
    if (user == NULL) {
        return ST_NOT_FOUND;
    }
    int catalogue_size = 0;
    const Exercise *catalog = dom_catalog(&catalogue_size);
    int maximum = user->level + 1;
    if (maximum > 5) {
        maximum = 5;
    }
    PlanCandidate choices[16];
    int choice_count = 0;
    for (int index = 0; index < catalogue_size; index++) {
        const Exercise *item = &catalog[index];
        if (!dom_supports_goal(item, user->goal)) {
            continue;
        }
        if ((item->equipment & user->equipment) != item->equipment) {
            continue;
        }
        if (item->intensity > maximum) {
            continue;
        }
        int score = 40 - abs(item->intensity - maximum) * 5;
        score += (7 - dom_goal_rank(user->goal, item->muscle)) * 4;
        choices[choice_count].sort_score = -score;
        choices[choice_count].ex_id = item->ex_id;
        choices[choice_count].exercise = item;
        choice_count++;
    }
    qsort(choices, (size_t)choice_count, sizeof(PlanCandidate), plan_candidate_cmp);
    if (choice_count == 0) {
        return ST_EMPTY;
    }
    const Exercise *selected[4];
    int selected_count = 0;
    for (int index = 0; index < choice_count && selected_count < 4; index++) {
        bool seen = false;
        for (int prior = 0; prior < selected_count; prior++) {
            if (strcmp(selected[prior]->muscle, choices[index].exercise->muscle) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            selected[selected_count] = choices[index].exercise;
            selected_count++;
        }
    }
    for (int index = 0; index < choice_count && selected_count < 4; index++) {
        bool seen = false;
        for (int prior = 0; prior < selected_count; prior++) {
            if (selected[prior] == choices[index].exercise) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            selected[selected_count] = choices[index].exercise;
            selected_count++;
        }
    }
    int sets = 2 + (user->level >= 3 ? 1 : 0) + (user->level >= 5 ? 1 : 0);
    int reps = 0;
    if (strcmp(user->goal, "WL") == 0) {
        reps = 10 + (5 - user->level) * 2;
    } else if (strcmp(user->goal, "MG") == 0) {
        reps = 6 + user->level * 2;
    } else {
        reps = 12 + user->level * 3;
    }
    char line[MAX_LINE_BYTES];
    snprintf(line, sizeof(line), "PLAN %s %d", uid_token, selected_count);
    resp_add(response, line);
    for (int index = 0; index < selected_count; index++) {
        snprintf(line, sizeof(line), "ITEM %s %d %d",
                 selected[index]->ex_id, sets, reps);
        resp_add(response, line);
    }
    return ST_OK;
}
