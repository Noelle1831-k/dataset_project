#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int player_army(const App *app, int out[4]) {
    const Kingdom *player = &app->kingdoms[0];
    for (int index = 0; index < UNIT_COUNT; index += 1) {
        out[index] = player->army[index];
    }
    return UNIT_COUNT;
}

int score_board(const App *app, int out[KINGDOM_COUNT]) {
    for (int index = 0; index < app->count; index += 1) {
        out[index] = score(&app->kingdoms[index]);
    }
    qsort(out, (size_t)app->count, sizeof(int), compare_ints);
    return app->count;
}

StatsSummary summary(const App *app) {
    int values[KINGDOM_COUNT];
    int count = score_board(app, values);
    int total = 0;
    for (int index = 0; index < count; index += 1) {
        total += values[index];
    }
    StatsSummary result;
    result.mean = total / count;
    result.median = (values[2] + values[3]) / 2;
    result.high = values[count - 1];
    result.low = values[0];
    return result;
}

int stats_lines(const App *app, char *lines[2]) {
    int army[UNIT_COUNT];
    player_army(app, army);
    int total = 0;
    for (int index = 0; index < UNIT_COUNT; index += 1) {
        total += army[index];
    }
    StatsSummary figures = summary(app);
    snprintf(lines[0], 160, "STATS ARMY %d %d %d %d %d", army[0], army[1],
             army[2], army[3], total);
    snprintf(lines[1], 160, "STATS SCORE %d %d %d %d", figures.mean,
             figures.median, figures.high, figures.low);
    return 2;
}
