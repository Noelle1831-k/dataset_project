#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static void do_init(App *app, const Line *line) {
    if (line->count != 4) {
        fail("ARG_COUNT");
        return;
    }
    long long fuel = 0;
    if (!parse_int(line->tokens[3], &fuel)) {
        fail("ARG_TYPE");
        return;
    }
    if (app->has_session) {
        fail("SESSION_ACTIVE");
        return;
    }
    const Car *car = find_car(line->tokens[1]);
    if (car == NULL) {
        fail("UNKNOWN_CAR");
        return;
    }
    const Track *track = find_track(line->tokens[2]);
    if (track == NULL) {
        fail("UNKNOWN_TRACK");
        return;
    }
    if (!in_range(fuel, 40, 200)) {
        fail("FUEL_RANGE");
        return;
    }
    session_init(&app->session, car, track, (int)fuel);
    app->has_session = 1;
    printf("INIT %s %s fuel=%lld\n", car->id, track->id, fuel);
}

static void do_setup(App *app, const Line *line) {
    if (line->count != 4) {
        fail("ARG_COUNT");
        return;
    }
    long long values[3];
    int index = 0;
    while (index < 3) {
        if (!parse_int(line->tokens[index + 1], &values[index])) {
            fail("ARG_TYPE");
            return;
        }
        index += 1;
    }
    if (!app->has_session) {
        fail("NO_SESSION");
        return;
    }
    SetupResult result = apply_setup(&app->session, values[0], values[1], values[2]);
    if (!result.ok) {
        fail(result.err);
        return;
    }
    printf("SETUP grip=%lld power=%lld weight=%lld\n", values[0], values[1], values[2]);
}

static void do_drift(App *app, const Line *line) {
    if (line->count != 4) {
        fail("ARG_COUNT");
        return;
    }
    long long values[3];
    int index = 0;
    while (index < 3) {
        if (!parse_int(line->tokens[index + 1], &values[index])) {
            fail("ARG_TYPE");
            return;
        }
        index += 1;
    }
    if (!app->has_session) {
        fail("NO_SESSION");
        return;
    }
    const Car *car = find_car(app->session.car);
    const Track *track = find_track(app->session.track);
    int corner = app->session.corner_index;
    DriftResult result = apply_drift(&app->session, car, track, values[0], values[1], values[2]);
    if (!result.ok) {
        fail(result.err);
        return;
    }
    printf("DRIFT score=%lld total=%lld combo=%d fuel=%d corner=%d\n", result.gain,
           app->session.score, app->session.combo, app->session.fuel, corner);
}

static void do_undo(App *app, const Line *line) {
    if (line->count != 1) {
        fail("ARG_COUNT");
        return;
    }
    if (!app->has_session) {
        fail("NO_SESSION");
        return;
    }
    Snapshot record;
    if (!undo(&app->session, &record)) {
        fail("NO_HISTORY");
        return;
    }
    printf("UNDO %s score=%lld combo=%d fuel=%d\n", record.kind, app->session.score,
           app->session.combo, app->session.fuel);
}

static void do_finish(App *app, const Line *line) {
    if (line->count != 1) {
        fail("ARG_COUNT");
        return;
    }
    if (!app->has_session) {
        fail("NO_SESSION");
        return;
    }
    const Car *car = find_car(app->session.car);
    const Track *track = find_track(app->session.track);
    FinishResult result = finish_run(&app->session, &app->garage, car, track);
    if (!result.ok) {
        fail(result.err);
        return;
    }
    app->has_session = 0;
    printf("FINISH run=%d score=%lld drifts=%d combo=%d\n", result.run.run_id,
           result.run.score, result.run.drifts, result.run.max_combo);
}

static void do_drop(App *app, const Line *line) {
    if (line->count != 2) {
        fail("ARG_COUNT");
        return;
    }
    long long run_id = 0;
    if (!parse_int(line->tokens[1], &run_id)) {
        fail("ARG_TYPE");
        return;
    }
    Run dropped;
    memset(&dropped, 0, sizeof(Run));
    if (!garage_drop(&app->garage, (int)run_id, &dropped)) {
        fail("UNKNOWN_RUN");
        return;
    }
    printf("DROP run=%d score=%lld\n", dropped.run_id, dropped.score);
}

static void do_state(App *app, const Line *line) {
    if (line->count != 1) {
        fail("ARG_COUNT");
        return;
    }
    if (!app->has_session) {
        printf("STATE none\n");
        return;
    }
    const Track *track = find_track(app->session.track);
    char text[256];
    format_state(&app->session, track, text, sizeof(text));
    printf("%s\n", text);
}

static void do_rank(App *app, const Line *line) {
    if (line->count < 2 || line->count > 3) {
        fail("ARG_COUNT");
        return;
    }
    long long limit = 0;
    if (!parse_int(line->tokens[1], &limit)) {
        fail("ARG_TYPE");
        return;
    }
    if (!in_range(limit, 1, 1000)) {
        fail("K_RANGE");
        return;
    }
    const char *car_id = NULL;
    if (line->count == 3) {
        const Car *car = find_car(line->tokens[2]);
        if (car == NULL) {
            fail("UNKNOWN_CAR");
            return;
        }
        car_id = car->id;
    }
    Run filtered[RUN_LIMIT];
    int filtered_count = filter_runs(app->garage.runs, app->garage.run_count, car_id,
                                     filtered, RUN_LIMIT);
    Run ordered[RUN_LIMIT];
    int shown = rank_runs(filtered, filtered_count, (int)limit, ordered);
    char text[160];
    format_rank_header(shown, text, sizeof(text));
    printf("%s\n", text);
    int index = 0;
    while (index < shown) {
        format_rank_entry(index + 1, &ordered[index], text, sizeof(text));
        printf("%s\n", text);
        index += 1;
    }
}

static void do_stats(App *app, const Line *line) {
    if (line->count != 1) {
        fail("ARG_COUNT");
        return;
    }
    Stats stats;
    compute_stats(app->garage.runs, app->garage.run_count, &stats);
    char text[256];
    format_stats(&stats, text, sizeof(text));
    printf("%s\n", text);
}

static int route(App *app, const Line *line) {
    const char *cmd = line->tokens[0];
    if (strcmp(cmd, "QUIT") == 0) {
        return 0;
    }
    if (strcmp(cmd, "INIT") == 0) {
        do_init(app, line);
        return 1;
    }
    if (strcmp(cmd, "SETUP") == 0) {
        do_setup(app, line);
        return 1;
    }
    if (strcmp(cmd, "DRIFT") == 0) {
        do_drift(app, line);
        return 1;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        do_undo(app, line);
        return 1;
    }
    if (strcmp(cmd, "FINISH") == 0) {
        do_finish(app, line);
        return 1;
    }
    if (strcmp(cmd, "DROP") == 0) {
        do_drop(app, line);
        return 1;
    }
    if (strcmp(cmd, "STATE") == 0) {
        do_state(app, line);
        return 1;
    }
    if (strcmp(cmd, "RANK") == 0) {
        do_rank(app, line);
        return 1;
    }
    if (strcmp(cmd, "STATS") == 0) {
        do_stats(app, line);
        return 1;
    }
    fail("UNKNOWN_CMD");
    return 1;
}

int main(void) {
    App *app = (App *)malloc(sizeof(App));
    if (app == NULL) {
        return 1;
    }
    memset(app, 0, sizeof(App));
    app->has_session = 0;
    app->garage.next_id = 1;
    char buffer[512];
    Line line;
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        split_line(buffer, &line);
        if (line.count == 0) {
            continue;
        }
        if (!route(app, &line)) {
            break;
        }
        fflush(stdout);
    }
    free(app);
    return 0;
}
