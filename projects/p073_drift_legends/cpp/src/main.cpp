#include "app.hpp"

#include <iostream>

static void fail(std::vector<std::string> &out, const std::string &code) {
    out.push_back("ERR " + code);
}

static void doInit(App &app, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 3) {
        fail(out, "ARG_COUNT");
        return;
    }
    long long fuel = 0;
    if (!parseInt(args[2], fuel)) {
        fail(out, "ARG_TYPE");
        return;
    }
    if (app.hasSession) {
        fail(out, "SESSION_ACTIVE");
        return;
    }
    const Car *car = findCar(args[0]);
    if (car == NULL) {
        fail(out, "UNKNOWN_CAR");
        return;
    }
    const Track *track = findTrack(args[1]);
    if (track == NULL) {
        fail(out, "UNKNOWN_TRACK");
        return;
    }
    if (!inRange(fuel, 40, 200)) {
        fail(out, "FUEL_RANGE");
        return;
    }
    app.session = newSession(*car, *track, static_cast<int>(fuel));
    app.hasSession = true;
    out.push_back("INIT " + car->id + " " + track->id + " fuel=" + std::to_string(fuel));
}

static void doSetup(App &app, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 3) {
        fail(out, "ARG_COUNT");
        return;
    }
    std::vector<long long> values;
    if (!parseArgs(args, values)) {
        fail(out, "ARG_TYPE");
        return;
    }
    if (!app.hasSession) {
        fail(out, "NO_SESSION");
        return;
    }
    SetupResult result = applySetup(app.session, values[0], values[1], values[2]);
    if (!result.ok) {
        fail(out, result.err);
        return;
    }
    std::string line = "SETUP grip=" + std::to_string(values[0]);
    line += " power=" + std::to_string(values[1]);
    line += " weight=" + std::to_string(values[2]);
    out.push_back(line);
}

static void doDrift(App &app, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 3) {
        fail(out, "ARG_COUNT");
        return;
    }
    std::vector<long long> values;
    if (!parseArgs(args, values)) {
        fail(out, "ARG_TYPE");
        return;
    }
    if (!app.hasSession) {
        fail(out, "NO_SESSION");
        return;
    }
    const Car *car = findCar(app.session.car);
    const Track *track = findTrack(app.session.track);
    int corner = app.session.cornerIndex;
    DriftResult result = applyDrift(app.session, *car, *track, values[0], values[1], values[2]);
    if (!result.ok) {
        fail(out, result.err);
        return;
    }
    std::string line = "DRIFT score=" + std::to_string(result.gain);
    line += " total=" + std::to_string(app.session.score);
    line += " combo=" + std::to_string(app.session.combo);
    line += " fuel=" + std::to_string(app.session.fuel);
    line += " corner=" + std::to_string(corner);
    out.push_back(line);
}

static void doUndo(App &app, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (!args.empty()) {
        fail(out, "ARG_COUNT");
        return;
    }
    if (!app.hasSession) {
        fail(out, "NO_SESSION");
        return;
    }
    SnapshotRecord record;
    if (!undo(app.session, record)) {
        fail(out, "NO_HISTORY");
        return;
    }
    std::string line = "UNDO " + record.kind;
    line += " score=" + std::to_string(app.session.score);
    line += " combo=" + std::to_string(app.session.combo);
    line += " fuel=" + std::to_string(app.session.fuel);
    out.push_back(line);
}

static void doFinish(App &app, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (!args.empty()) {
        fail(out, "ARG_COUNT");
        return;
    }
    if (!app.hasSession) {
        fail(out, "NO_SESSION");
        return;
    }
    const Car *car = findCar(app.session.car);
    const Track *track = findTrack(app.session.track);
    FinishResult result = finishRun(app.session, app.garage, *car, *track);
    if (!result.ok) {
        fail(out, result.err);
        return;
    }
    app.hasSession = false;
    std::string line = "FINISH run=" + std::to_string(result.run.runId);
    line += " score=" + std::to_string(result.run.score);
    line += " drifts=" + std::to_string(result.run.drifts);
    line += " combo=" + std::to_string(result.run.maxCombo);
    out.push_back(line);
}

static void doDrop(App &app, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 1) {
        fail(out, "ARG_COUNT");
        return;
    }
    long long runId = 0;
    if (!parseInt(args[0], runId)) {
        fail(out, "ARG_TYPE");
        return;
    }
    Run dropped;
    if (!dropRun(app.garage, static_cast<int>(runId), dropped)) {
        fail(out, "UNKNOWN_RUN");
        return;
    }
    std::string line = "DROP run=" + std::to_string(dropped.runId);
    line += " score=" + std::to_string(dropped.score);
    out.push_back(line);
}

static void doState(App &app, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (!args.empty()) {
        fail(out, "ARG_COUNT");
        return;
    }
    if (!app.hasSession) {
        out.push_back("STATE none");
        return;
    }
    const Track *track = findTrack(app.session.track);
    out.push_back(formatState(app.session, *track));
}

static void doRank(App &app, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.empty() || args.size() > 2) {
        fail(out, "ARG_COUNT");
        return;
    }
    long long limit = 0;
    if (!parseInt(args[0], limit)) {
        fail(out, "ARG_TYPE");
        return;
    }
    if (limit < 1 || limit > 1000) {
        fail(out, "K_RANGE");
        return;
    }
    const std::string *carId = NULL;
    if (args.size() == 2) {
        const Car *car = findCar(args[1]);
        if (car == NULL) {
            fail(out, "UNKNOWN_CAR");
            return;
        }
        carId = &car->id;
    }
    std::vector<Run> runs = filterRuns(app.garage.runs, carId);
    std::vector<Run> ordered = rankRuns(runs, static_cast<int>(limit));
    std::vector<std::string> lines = formatRank(ordered);
    for (std::size_t i = 0; i < lines.size(); ++i) {
        out.push_back(lines[i]);
    }
}

static void doStats(App &app, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (!args.empty()) {
        fail(out, "ARG_COUNT");
        return;
    }
    Stats stats = computeStats(app.garage.runs);
    out.push_back(formatStats(stats));
}

static bool route(App &app, const std::string &cmd, const std::vector<std::string> &args,
                  std::vector<std::string> &out) {
    if (cmd == "QUIT") {
        return false;
    }
    if (cmd == "INIT") {
        doInit(app, args, out);
        return true;
    }
    if (cmd == "SETUP") {
        doSetup(app, args, out);
        return true;
    }
    if (cmd == "DRIFT") {
        doDrift(app, args, out);
        return true;
    }
    if (cmd == "UNDO") {
        doUndo(app, args, out);
        return true;
    }
    if (cmd == "FINISH") {
        doFinish(app, args, out);
        return true;
    }
    if (cmd == "DROP") {
        doDrop(app, args, out);
        return true;
    }
    if (cmd == "STATE") {
        doState(app, args, out);
        return true;
    }
    if (cmd == "RANK") {
        doRank(app, args, out);
        return true;
    }
    if (cmd == "STATS") {
        doStats(app, args, out);
        return true;
    }
    fail(out, "UNKNOWN_CMD");
    return true;
}

int main(void) {
    App app;
    app.hasSession = false;
    app.garage.nextId = 1;
    std::string line;
    std::vector<std::string> out;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        out.clear();
        bool running = route(app, tokens[0], args, out);
        for (std::size_t i = 0; i < out.size(); ++i) {
            std::cout << out[i] << "\n";
        }
        if (!running) {
            break;
        }
    }
    return 0;
}
