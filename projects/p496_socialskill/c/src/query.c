#include "app.h"

void print_query_skill(const State *st, int skill) {
    long long attempts = 0;
    long long points = 0;
    long long score_sum = 0;
    for (int i = 0; i < st->user_count; i++) {
        const SkillSlot *slot = &st->users[i].skills[skill];
        attempts += slot->attempts;
        points += slot->points;
        score_sum += slot->score_sum;
    }
    print_skill_line(skill_name(skill), attempts, points, score_sum);
}

void print_query_user(const State *st, const char *uid) {
    for (int i = 0; i < st->user_count; i++) {
        if (strcmp(st->users[i].uid, uid) == 0) {
            print_user_line(&st->users[i]);
            return;
        }
    }
    printf("ERR UNKNOWN_USER\n");
}

void query_command(const State *st, int argc, char **argv) {
    if (argc == 1) {
        if (strcmp(argv[0], "STATS") == 0) {
            print_global_stats(st);
            return;
        }
        printf("ERR ARGS\n");
        return;
    }
    if (argc == 2) {
        if (strcmp(argv[0], "SKILL") == 0) {
            int skill = skill_index(argv[1]);
            if (skill < 0) {
                printf("ERR SKILL\n");
                return;
            }
            print_query_skill(st, skill);
            return;
        }
        if (strcmp(argv[0], "USER") == 0) {
            if (!is_ident(argv[1])) {
                printf("ERR ID\n");
                return;
            }
            print_query_user(st, argv[1]);
            return;
        }
    }
    printf("ERR ARGS\n");
}
