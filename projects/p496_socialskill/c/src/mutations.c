#include "app.h"

long long awarded_points(int base, int score) {
    long long value = (long long)base * score / 100;
    if (score >= 90) {
        value += 5;
    }
    if (score < 50) {
        value = value / 2;
    }
    return value;
}

void cmd_user(State *st, UndoStack *stack, int argc, char **argv) {
    if (argc != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(argv[0])) {
        printf("ERR ID\n");
        return;
    }
    long long level = 0;
    if (!parse_int(argv[1], &level) || !in_range(level, 1, 10)) {
        printf("ERR LEVEL\n");
        return;
    }
    if (find_user(st, argv[0]) != NULL) {
        printf("ERR USER_EXISTS\n");
        return;
    }
    add_user(st, argv[0], (int)level);
    push_undo(stack, UNDO_USER, argv[0], 0);
    printf("OK USER %s %lld\n", argv[0], level);
}

void cmd_exercise(State *st, UndoStack *stack, int argc, char **argv) {
    if (argc != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(argv[0])) {
        printf("ERR ID\n");
        return;
    }
    int skill = skill_index(argv[1]);
    if (skill < 0) {
        printf("ERR SKILL\n");
        return;
    }
    long long difficulty = 0;
    if (!parse_int(argv[2], &difficulty) || !in_range(difficulty, 1, 5)) {
        printf("ERR DIFF\n");
        return;
    }
    if (find_exercise(st, argv[0]) != NULL) {
        printf("ERR EX_EXISTS\n");
        return;
    }
    add_exercise(st, argv[0], skill, (int)difficulty);
    push_undo(stack, UNDO_EXERCISE, argv[0], 0);
    printf("OK EXERCISE %s %s %lld\n", argv[0], skill_name(skill), difficulty);
}

void cmd_log(State *st, UndoStack *stack, int argc, char **argv) {
    if (argc != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(argv[0]) || !is_ident(argv[1])) {
        printf("ERR ID\n");
        return;
    }
    User *user = find_user(st, argv[0]);
    if (user == NULL) {
        printf("ERR UNKNOWN_USER\n");
        return;
    }
    Exercise *ex = find_exercise(st, argv[1]);
    if (ex == NULL) {
        printf("ERR UNKNOWN_EX\n");
        return;
    }
    long long score_value = 0;
    if (!parse_int(argv[2], &score_value) || !in_range(score_value, 0, 100)) {
        printf("ERR SCORE\n");
        return;
    }
    int score = (int)score_value;
    long long gain = awarded_points(ex->base, score);
    user->attempts += 1;
    user->points += gain;
    user->score_sum += score;
    if (score > user->best) {
        user->best = score;
    }
    SkillSlot *slot = &user->skills[ex->skill];
    slot->attempts += 1;
    slot->points += (int)gain;
    slot->score_sum += score;
    LogRecord rec;
    memset(&rec, 0, sizeof(LogRecord));
    copy_text(rec.uid, user->uid, MAX_IDENT + 1);
    copy_text(rec.eid, ex->eid, MAX_IDENT + 1);
    rec.skill = ex->skill;
    rec.score = score;
    rec.awarded = gain;
    append_log(st, &rec);
    push_undo(stack, UNDO_LOG, user->uid, 0);
    printf("LOG %s %s %lld %lld\n", user->uid, ex->eid, gain, user->points);
    if (user->goal > 0 && user->points >= user->goal) {
        printf("GOAL_MET %s %lld\n", user->uid, user->points);
    }
}

void cmd_goal(State *st, UndoStack *stack, int argc, char **argv) {
    if (argc != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!is_ident(argv[0])) {
        printf("ERR ID\n");
        return;
    }
    long long target = 0;
    if (!parse_int(argv[1], &target) || !in_range(target, 0, 100000)) {
        printf("ERR GOAL\n");
        return;
    }
    User *user = find_user(st, argv[0]);
    if (user == NULL) {
        printf("ERR UNKNOWN_USER\n");
        return;
    }
    int previous = user->goal;
    user->goal = (int)target;
    push_undo(stack, UNDO_GOAL, user->uid, previous);
    printf("OK GOAL %s %lld\n", user->uid, target);
}
