#include "app.h"

static int dispatch(Session *session, char **tokens, int count) {
    const char *command = tokens[0];
    if (strcmp(command, "INIT") == 0) {
        int track = 0;
        int level = 0;
        if (count != 3 || !parse_bounded(tokens[1], 1000, 9000, &track)
            || !parse_bounded(tokens[2], 1, 5, &level)) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        history_clear(session);
        memset(session, 0, sizeof(Session));
        session->track_grip = track;
        session->difficulty = level;
        session->initialized = 1;
        printf("OK INIT\n");
        return 1;
    }
    if (strcmp(command, "QUIT") == 0) {
        return 0;
    }
    if (!session->initialized) {
        printf("ERR NO_INIT\n");
        return 1;
    }
    if (strcmp(command, "ADD") == 0) {
        int power = 0;
        int grip = 0;
        int weight = 0;
        if (count != 5 || !valid_id(tokens[1])
            || !parse_bounded(tokens[2], 100, 900, &power)
            || !parse_bounded(tokens[3], 100, 900, &grip)
            || !parse_bounded(tokens[4], 800, 2000, &weight)) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        mutation_add(session, tokens[1], power, grip, weight);
        return 1;
    }
    if (strcmp(command, "TUNE") == 0) {
        int power = 0;
        int grip = 0;
        int weight = 0;
        if (count != 5 || !valid_id(tokens[1])
            || !parse_bounded(tokens[2], 100, 900, &power)
            || !parse_bounded(tokens[3], 100, 900, &grip)
            || !parse_bounded(tokens[4], 800, 2000, &weight)) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        mutation_tune(session, tokens[1], power, grip, weight);
        return 1;
    }
    if (strcmp(command, "DEL") == 0) {
        if (count != 2 || !valid_id(tokens[1])) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        mutation_delete(session, tokens[1]);
        return 1;
    }
    if (strcmp(command, "RUN") == 0) {
        if (count < 3 || count > 7 || !valid_id(tokens[1]) || !valid_id(tokens[2])) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        int angles[MAX_ANGLES];
        int angle_count = 0;
        int index = 3;
        while (index < count) {
            int angle = 0;
            if (!parse_bounded(tokens[index], -180, 180, &angle) || angle == 0) {
                printf("ERR BAD_ARGS\n");
                return 1;
            }
            angles[angle_count] = angle;
            angle_count += 1;
            index += 1;
        }
        mutation_run(session, tokens[1], tokens[2], angles, angle_count);
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        int steps = 0;
        if (count != 2 || !parse_bounded(tokens[1], 1, 100, &steps)) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        printf("OK UNDO %d\n", history_undo(session, steps));
        return 1;
    }
    if (strcmp(command, "TOP") == 0) {
        int limit = 0;
        int minimum = 0;
        if (count != 2 && count != 3) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        if (!parse_bounded(tokens[1], 1, 100, &limit)) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        if (count == 3 && !parse_bounded(tokens[2], 0, 1000000, &minimum)) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        ranking_print_top(session, limit, (long long)minimum);
        return 1;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            printf("ERR BAD_ARGS\n");
            return 1;
        }
        analytics_print_stats(session);
        return 1;
    }
    printf("ERR UNKNOWN_CMD\n");
    return 1;
}

int main(void) {
    Session session;
    memset(&session, 0, sizeof(session));
    char line[2048];
    char *tokens[16];
    int running = 1;
    while (running && fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, 16);
        if (count == 0) {
            continue;
        }
        running = dispatch(&session, tokens, count);
    }
    history_clear(&session);
    return 0;
}
