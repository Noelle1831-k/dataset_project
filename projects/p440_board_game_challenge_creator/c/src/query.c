#include "app.h"

static int play_matches(const Play *play, const char *view) {
    if (strcmp(view, "VALID") == 0) {
        return play->valid == 1;
    }
    if (strcmp(view, "INVALID") == 0) {
        return play->valid == 0;
    }
    return 1;
}

static void add_info(const Challenge *challenge, Output *out) {
    char line[OUT_LEN];
    snprintf(line, sizeof(line), "CHALLENGE %s %s %d %d %d %s %d %d %d %d",
        challenge->id, challenge->name, challenge->minp, challenge->maxp,
        challenge->difficulty, challenge->mode, challenge->target,
        challenge->budget, challenge->mission_count, challenge->play_count);
    output_add(out, line);
}

static void add_mission_lines(const Challenge *challenge, int required_only,
    Output *out) {
    for (int i = 0; i < challenge->mission_count; i += 1) {
        const Mission *mission = &challenge->missions[i];
        if (required_only && mission->required == 0) {
            continue;
        }
        char line[OUT_LEN];
        snprintf(line, sizeof(line), "MISSION %s %d %d %d", mission->id,
            mission->points, mission->cost, mission->required);
        output_add(out, line);
    }
}

static void add_play_line(const Play *play, Output *out) {
    char line[OUT_LEN];
    snprintf(line, sizeof(line), "PLAY %s %d %d %d %d %d %d %d", play->pid,
        play->raw, play->bonus, play->total, play->extra, play->mission_cost,
        play->spend, play->valid);
    output_add(out, line);
}

ErrorCode query_answer(Challenge *challenge, const char *view, Output *out) {
    if (strcmp(view, "INFO") == 0) {
        add_info(challenge, out);
        return ERR_NONE;
    }
    if (strcmp(view, "MISSIONS") == 0) {
        add_mission_lines(challenge, 0, out);
        return ERR_NONE;
    }
    if (strcmp(view, "PLAYS") != 0 && strcmp(view, "VALID") != 0 &&
        strcmp(view, "INVALID") != 0) {
        return ERR_BAD_ARGS;
    }
    for (int i = 0; i < challenge->play_count; i += 1) {
        const Play *play = &challenge->plays[i];
        if (!play_matches(play, view)) {
            continue;
        }
        add_play_line(play, out);
    }
    return ERR_NONE;
}
