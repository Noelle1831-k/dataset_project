#include "common.h"

const char *const MUSCLE_NAMES[MUS_COUNT] = {"CHEST", "BACK", "LEGS", "CORE", "ARMS", "CARDIO"};
const char *const GOAL_NAMES[GOAL_COUNT] = {"STRENGTH", "FATLOSS", "ENDURANCE", "MOBILITY"};
const char *const EQUIP_NAMES[6] = {"NONE", "DB", "BAR", "MACH", "CARDIO", "ANY"};

const char *dom_muscle_name(Muscle muscle) { return MUSCLE_NAMES[(int)muscle]; }
const char *dom_goal_name(Goal goal) { return GOAL_NAMES[(int)goal]; }
const char *dom_equip_name(Equip equip) { return EQUIP_NAMES[(int)equip]; }

StatusCode dom_build_exercise(const Line *line, Exercise *out) {
    StatusCode st;
    memset(out, 0, sizeof(*out));
    st = lex_require(line, "id name muscle level equip dur", NULL);
    if (st != ST_OK) return st;
    const char *name = lex_value(line, "name");
    size_t name_len = strlen(name);
    if (name_len == 0 || name_len > 20) return ST_BAD_ARG;
    for (size_t i = 0; i < name_len; ++i) {
        if (!isalnum((unsigned char)name[i])) return ST_BAD_ARG;
    }
    st = lex_id(line, "id", out->id, sizeof(out->id));
    if (st != ST_OK) return st;
    strcpy(out->name, name);
    int index = 0;
    st = lex_enum(line, "muscle", MUSCLE_NAMES, MUS_COUNT, &index);
    if (st != ST_OK) return st;
    out->muscle = (Muscle)index;
    int64_t number = 0;
    st = lex_int(line, "level", 1, 5, &number);
    if (st != ST_OK) return st;
    out->level = (int)number;
    st = lex_enum(line, "equip", EQUIP_NAMES, 5, &index);
    if (st != ST_OK) return st;
    out->equip = (Equip)index;
    st = lex_int(line, "dur", 5, 90, &number);
    if (st != ST_OK) return st;
    out->dur = (int)number;
    return ST_OK;
}

StatusCode dom_build_client(const Line *line, Client *out) {
    StatusCode st;
    memset(out, 0, sizeof(*out));
    st = lex_require(line, "id goal level equip minutes", NULL);
    if (st != ST_OK) return st;
    st = lex_id(line, "id", out->id, sizeof(out->id));
    if (st != ST_OK) return st;
    int index = 0;
    st = lex_enum(line, "goal", GOAL_NAMES, GOAL_COUNT, &index);
    if (st != ST_OK) return st;
    out->goal = (Goal)index;
    int64_t number = 0;
    st = lex_int(line, "level", 1, 5, &number);
    if (st != ST_OK) return st;
    out->level = (int)number;
    st = lex_enum(line, "equip", EQUIP_NAMES, 6, &index);
    if (st != ST_OK) return st;
    out->equip = (Equip)index;
    st = lex_int(line, "minutes", 15, 120, &number);
    if (st != ST_OK) return st;
    out->minutes = (int)number;
    return ST_OK;
}

bool dom_compatible(const Client *client, const Exercise *exercise) {
    if (exercise->level > client->level) return false;
    return exercise->equip == EQ_NONE || client->equip == EQ_ANY || exercise->equip == client->equip;
}

int dom_focus_cycle(Goal goal, const Muscle **out) {
    static const Muscle STRENGTH[] = {MUS_CHEST, MUS_BACK, MUS_LEGS, MUS_ARMS};
    static const Muscle FATLOSS[] = {MUS_CARDIO, MUS_LEGS, MUS_CORE};
    static const Muscle MOBILITY[] = {MUS_CORE, MUS_BACK, MUS_LEGS};
    if (goal == GOAL_STRENGTH) {
        *out = STRENGTH;
        return 4;
    }
    if (goal == GOAL_FATLOSS || goal == GOAL_ENDURANCE) {
        *out = FATLOSS;
        return 3;
    }
    *out = MOBILITY;
    return 3;
}

void dom_prescription(Goal goal, int *sets, int *reps) {
    if (goal == GOAL_STRENGTH) {
        *sets = 4;
        *reps = 8;
    } else if (goal == GOAL_FATLOSS) {
        *sets = 3;
        *reps = 15;
    } else if (goal == GOAL_ENDURANCE) {
        *sets = 3;
        *reps = 20;
    } else {
        *sets = 2;
        *reps = 12;
    }
}
