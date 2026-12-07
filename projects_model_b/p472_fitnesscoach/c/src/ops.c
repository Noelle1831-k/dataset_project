#include "common.h"

static Muscle g_focus;

static int ops_cmp_plan(const void *left, const void *right) {
    const Exercise *a = *(Exercise *const *)left;
    const Exercise *b = *(Exercise *const *)right;
    bool a_match = a->muscle == g_focus;
    bool b_match = b->muscle == g_focus;
    if (a_match != b_match) return a_match ? -1 : 1;
    if (a->dur != b->dur) return a->dur > b->dur ? -1 : 1;
    return strcmp(a->id, b->id);
}

StatusCode ops_register(Engine *eng, const Line *line, Lines *out) {
    Client client;
    StatusCode st = dom_build_client(line, &client);
    if (st != ST_OK) return st;
    if (reg_find_client(&eng->reg, client.id) != NULL) return ST_DUP;
    if (eng->reg.nclients >= MAX_CLIENTS) return ST_LIMIT;
    eng->step += 1;
    jrn_push(&eng->journal, &eng->reg, eng->step);
    eng->reg.clients[eng->reg.nclients] = client;
    eng->reg.nclients += 1;
    out_add(out, "OK REGISTER id=%s goal=%s users=%d",
            client.id, dom_goal_name(client.goal), reg_client_count(&eng->reg));
    return ST_OK;
}

StatusCode ops_addex(Engine *eng, const Line *line, Lines *out) {
    Exercise exercise;
    StatusCode st = dom_build_exercise(line, &exercise);
    if (st != ST_OK) return st;
    if (reg_find_exercise(&eng->reg, exercise.id) != NULL) return ST_DUP;
    if (eng->reg.nex >= MAX_EXERCISES) return ST_LIMIT;
    eng->step += 1;
    jrn_push(&eng->journal, &eng->reg, eng->step);
    eng->reg.exercises[eng->reg.nex] = exercise;
    eng->reg.nex += 1;
    out_add(out, "OK ADDEX id=%s count=%d", exercise.id, reg_exercise_count(&eng->reg));
    return ST_OK;
}

StatusCode ops_removeex(Engine *eng, const Line *line, Lines *out) {
    char id[16];
    StatusCode st = lex_require(line, "id", NULL);
    if (st != ST_OK) return st;
    st = lex_id(line, "id", id, sizeof(id));
    if (st != ST_OK) return st;
    Exercise *exercise = reg_find_exercise(&eng->reg, id);
    if (exercise == NULL) return ST_NOT_FOUND;
    ptrdiff_t index = exercise - eng->reg.exercises;
    eng->step += 1;
    jrn_push(&eng->journal, &eng->reg, eng->step);
    memmove(&eng->reg.exercises[index], &eng->reg.exercises[index + 1],
            sizeof(Exercise) * (size_t)(eng->reg.nex - (int)index - 1));
    eng->reg.nex -= 1;
    out_add(out, "OK REMOVEEX id=%s count=%d", id, reg_exercise_count(&eng->reg));
    return ST_OK;
}

StatusCode ops_plan(Engine *eng, const Line *line, Lines *out) {
    char id[16];
    StatusCode st = lex_require(line, "id weeks days", NULL);
    if (st != ST_OK) return st;
    st = lex_id(line, "id", id, sizeof(id));
    if (st != ST_OK) return st;
    int64_t weeks = 0, days = 0;
    st = lex_int(line, "weeks", 1, 4, &weeks);
    if (st != ST_OK) return st;
    st = lex_int(line, "days", 1, 5, &days);
    if (st != ST_OK) return st;
    Client *client = reg_find_client(&eng->reg, id);
    if (client == NULL) return ST_NOT_FOUND;
    Exercise *pool[MAX_EXERCISES];
    int npool = 0;
    for (int i = 0; i < eng->reg.nex; ++i) {
        if (dom_compatible(client, &eng->reg.exercises[i])) pool[npool++] = &eng->reg.exercises[i];
    }
    if (npool == 0) return ST_NO_EXERCISES;
    const Muscle *cycle = NULL;
    int ncycle = dom_focus_cycle(client->goal, &cycle);
    int sets = 0, reps = 0;
    dom_prescription(client->goal, &sets, &reps);
    out_add(out, "PLAN user=%s weeks=%d days=%d pool=%d", id, (int)weeks, (int)days, npool);
    int64_t total = 0;
    for (int index = 0; index < (int)(weeks * days); ++index) {
        int week = index / (int)days + 1;
        int day = index % (int)days + 1;
        Muscle focus = cycle[index % ncycle];
        Exercise *ranked[MAX_EXERCISES];
        memcpy(ranked, pool, sizeof(Exercise *) * (size_t)npool);
        g_focus = focus;
        qsort(ranked, (size_t)npool, sizeof(Exercise *), ops_cmp_plan);
        int take = npool < 3 ? npool : 3;
        int minutes = 0;
        char names[64] = "";
        for (int i = 0; i < take; ++i) {
            if (i > 0) strcat(names, ",");
            strcat(names, ranked[i]->id);
            minutes += ranked[i]->dur;
        }
        total += minutes;
        out_add(out, "DAY w=%d d=%d focus=%s ex=%s min=%d sets=%d reps=%d",
                week, day, dom_muscle_name(focus), names, minutes, sets, reps);
    }
    out_add(out, "OK PLAN user=%s days=%d total=%" PRId64 " pool=%d", id, (int)(weeks * days), total, npool);
    eng->step += 1;
    jrn_push(&eng->journal, &eng->reg, eng->step);
    client->has_plan = true;
    client->plan_weeks = (int)weeks;
    client->plan_days = (int)days;
    client->plan_total = total;
    return ST_OK;
}

StatusCode ops_log(Engine *eng, const Line *line, Lines *out) {
    char id[16], exercise_id[16];
    StatusCode st = lex_require(line, "id ex reps load", NULL);
    if (st != ST_OK) return st;
    st = lex_id(line, "id", id, sizeof(id));
    if (st != ST_OK) return st;
    st = lex_id(line, "ex", exercise_id, sizeof(exercise_id));
    if (st != ST_OK) return st;
    int64_t reps = 0, load = 0;
    st = lex_int(line, "reps", 1, 50, &reps);
    if (st != ST_OK) return st;
    st = lex_int(line, "load", 0, 500, &load);
    if (st != ST_OK) return st;
    Client *client = reg_find_client(&eng->reg, id);
    if (client == NULL) return ST_NOT_FOUND;
    Exercise *exercise = reg_find_exercise(&eng->reg, exercise_id);
    if (exercise == NULL) return ST_NOT_FOUND;
    if (!dom_compatible(client, exercise)) return ST_NOT_ELIGIBLE;
    int64_t volume = reps * load;
    eng->step += 1;
    jrn_push(&eng->journal, &eng->reg, eng->step);
    if (client->nsessions >= MAX_SESSIONS) {
        memmove(&client->sessions[0], &client->sessions[1],
                sizeof(int64_t) * (size_t)(MAX_SESSIONS - 1));
        client->nsessions = MAX_SESSIONS - 1;
    }
    client->sessions[client->nsessions++] = volume;
    client->count += 1;
    client->total += volume;
    if (volume > client->best) client->best = volume;
    client->muscles[(int)exercise->muscle] += volume;
    out_add(out, "OK LOG user=%s ex=%s volume=%" PRId64 " sessions=%d total=%" PRId64,
            id, exercise_id, volume, client->count, client->total);
    return ST_OK;
}

StatusCode ops_rollback(Engine *eng, const Line *line, Lines *out) {
    StatusCode st = lex_require(line, "", NULL);
    if (st != ST_OK) return st;
    Snapshot snapshot;
    st = jrn_pop(&eng->journal, &snapshot);
    if (st != ST_OK) return st;
    eng->reg = snapshot.state;
    out_add(out, "OK ROLLBACK step=%d depth=%d", snapshot.step, eng->journal.count);
    return ST_OK;
}
