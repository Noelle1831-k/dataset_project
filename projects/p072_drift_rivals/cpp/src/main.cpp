#include "app.hpp"

using namespace std;

// Command router and stdin -> stdout execution loop.

static string cmd_init(World &w, History &h, const vector<string> &args,
        vector<string> &out) {
    if (args.size() != 2) {
        return "BAD_SYNTAX";
    }
    long long base = 0;
    long long segments = 0;
    if (!to_int(args[0], base) || !in_range(base, 1, 1000)) {
        return "BAD_ARG";
    }
    if (!to_int(args[1], segments) || !in_range(segments, 1, 64)) {
        return "RANGE";
    }
    w.reset(static_cast<int>(base), static_cast<int>(segments));
    h.clear();
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "OK INIT base=%lld segments=%lld",
             base, segments);
    out.push_back(string(buffer));
    return "";
}

static string cmd_add(World &w, History &h, const vector<string> &args,
        vector<string> &out) {
    if (args.size() != 4) {
        return "BAD_SYNTAX";
    }
    long long cid = 0;
    long long grip = 0;
    long long power = 0;
    if (!to_int(args[0], cid)) {
        return "BAD_ARG";
    }
    if (!in_range(cid, 1, 100000)) {
        return "BAD_ARG";
    }
    if (!is_name(args[1])) {
        return "BAD_ARG";
    }
    if (!to_int(args[2], grip) || !to_int(args[3], power)) {
        return "RANGE";
    }
    if (!in_range(grip, 1, 100) || !in_range(power, 1, 100)) {
        return "RANGE";
    }
    if (w.find(static_cast<int>(cid)) != NULL) {
        return "DUP_ID";
    }
    h.push(w);
    w.add(static_cast<int>(cid), args[1], static_cast<int>(grip),
          static_cast<int>(power));
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "OK ADD_CAR %lld", cid);
    out.push_back(string(buffer));
    return "";
}

static string cmd_run(World &w, History &h, const vector<string> &args,
        vector<string> &out) {
    if (args.size() != 4) {
        return "BAD_SYNTAX";
    }
    long long cid = 0;
    long long speed = 0;
    long long entry = 0;
    long long drift = 0;
    if (!to_int(args[0], cid)) {
        return "BAD_ARG";
    }
    Car *car = w.find(static_cast<int>(cid));
    if (car == NULL) {
        return "NO_CAR";
    }
    if (!to_int(args[1], speed) || !to_int(args[2], entry)
            || !to_int(args[3], drift)) {
        return "RANGE";
    }
    if (!in_range(speed, 1, 300)) {
        return "RANGE";
    }
    if (!in_range(entry, 0, 100)) {
        return "RANGE";
    }
    if (!in_range(drift, 0, 100)) {
        return "RANGE";
    }
    h.push(w);
    RunResult result = simulate_run(w, *car, static_cast<int>(speed),
                                    static_cast<int>(entry),
                                    static_cast<int>(drift));
    char buffer[192];
    snprintf(buffer, sizeof(buffer),
             "OK RUN %lld score=%lld best=%lld damage=%d combo=%lld",
             cid, result.score, result.best, result.damage, result.combo);
    out.push_back(string(buffer));
    return "";
}

static string cmd_upgrade(World &w, History &h, const vector<string> &args,
        vector<string> &out) {
    if (args.size() != 3) {
        return "BAD_SYNTAX";
    }
    long long cid = 0;
    long long dg = 0;
    long long dp = 0;
    if (!to_int(args[0], cid)) {
        return "BAD_ARG";
    }
    Car *car = w.find(static_cast<int>(cid));
    if (car == NULL) {
        return "NO_CAR";
    }
    if (!to_int(args[1], dg) || !to_int(args[2], dp)) {
        return "RANGE";
    }
    if (!in_range(dg, -10, 10) || !in_range(dp, -10, 10)) {
        return "RANGE";
    }
    h.push(w);
    apply_upgrade(*car, static_cast<int>(dg), static_cast<int>(dp));
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "OK UPGRADE %lld grip=%d power=%d",
             cid, car->grip, car->power);
    out.push_back(string(buffer));
    return "";
}

static string cmd_undo(World &w, History &h, const vector<string> &args,
        vector<string> &out) {
    if (args.size() != 1) {
        return "BAD_SYNTAX";
    }
    long long k = 0;
    if (!to_int(args[0], k) || !in_range(k, 1, 2000)) {
        return "RANGE";
    }
    if (k > static_cast<long long>(h.depth())) {
        return "BAD_STATE";
    }
    h.rollback(w, static_cast<int>(k));
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "OK UNDO %lld", k);
    out.push_back(string(buffer));
    return "";
}

static string cmd_query(World &w, History &h, const vector<string> &args,
        vector<string> &out) {
    (void)h;
    if (args.size() == 2 && args[0] == "rank") {
        long long limit = 0;
        if (!to_int(args[1], limit) || !in_range(limit, 1, 100)) {
            return "LIMIT";
        }
        vector<string> lines = listing(w, static_cast<int>(limit));
        for (size_t i = 0; i < lines.size(); i += 1) {
            out.push_back(lines[i]);
        }
        return "";
    }
    if (args.size() != 1) {
        return "BAD_SYNTAX";
    }
    long long cid = 0;
    if (!to_int(args[0], cid)) {
        return "BAD_ARG";
    }
    string line;
    if (!lookup_line(w, static_cast<int>(cid), line)) {
        return "NO_CAR";
    }
    out.push_back(line);
    return "";
}

static string cmd_rank(World &w, History &h, const vector<string> &args,
        vector<string> &out) {
    (void)h;
    if (args.size() != 1) {
        return "BAD_SYNTAX";
    }
    long long limit = 0;
    if (!to_int(args[0], limit) || !in_range(limit, 1, 100)) {
        return "LIMIT";
    }
    vector<string> lines = listing(w, static_cast<int>(limit));
    for (size_t i = 0; i < lines.size(); i += 1) {
        out.push_back(lines[i]);
    }
    return "";
}

static string cmd_stats(World &w, History &h, const vector<string> &args,
        vector<string> &out) {
    (void)h;
    if (args.size() != 0) {
        return "BAD_SYNTAX";
    }
    Stats report = build_stats(w);
    out.push_back(stats_line(report));
    return "";
}

static string cmd_state(World &w, History &h, const vector<string> &args,
        vector<string> &out) {
    (void)h;
    if (args.size() != 0) {
        return "BAD_SYNTAX";
    }
    char buffer[160];
    snprintf(buffer, sizeof(buffer), "STATE base=%d segments=%d cars=%d runs=%lld",
             w.base, w.segments, w.count(), w.runs);
    out.push_back(string(buffer));
    vector<int> ids = w.ids();
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Car *car = w.find(ids[i]);
        if (car != NULL) {
            out.push_back(car_line(*car));
        }
    }
    return "";
}

static string dispatch(World &w, History &h, const vector<string> &tokens,
        vector<string> &out, bool &quit) {
    string name = tokens[0];
    quit = false;
    if (name == "QUIT") {
        quit = true;
        return "";
    }
    bool known = (name == "INIT") || (name == "ADD_CAR") || (name == "RUN")
        || (name == "UPGRADE") || (name == "UNDO") || (name == "QUERY")
        || (name == "RANK") || (name == "STATS") || (name == "STATE");
    if (!known) {
        out.push_back("ERR BAD_SYNTAX");
        return "";
    }
    if (!w.inited && name != "INIT") {
        out.push_back("ERR NO_INIT");
        return "";
    }
    string rest = "";
    if (name == "INIT") {
        rest = cmd_init(w, h, vector<string>(tokens.begin() + 1, tokens.end()),
                        out);
    } else if (name == "ADD_CAR") {
        rest = cmd_add(w, h, vector<string>(tokens.begin() + 1, tokens.end()),
                       out);
    } else if (name == "RUN") {
        rest = cmd_run(w, h, vector<string>(tokens.begin() + 1, tokens.end()),
                       out);
    } else if (name == "UPGRADE") {
        rest = cmd_upgrade(w, h, vector<string>(tokens.begin() + 1,
                                                tokens.end()), out);
    } else if (name == "UNDO") {
        rest = cmd_undo(w, h, vector<string>(tokens.begin() + 1, tokens.end()),
                        out);
    } else if (name == "QUERY") {
        rest = cmd_query(w, h, vector<string>(tokens.begin() + 1, tokens.end()),
                         out);
    } else if (name == "RANK") {
        rest = cmd_rank(w, h, vector<string>(tokens.begin() + 1, tokens.end()),
                        out);
    } else if (name == "STATS") {
        rest = cmd_stats(w, h, vector<string>(tokens.begin() + 1, tokens.end()),
                         out);
    } else if (name == "STATE") {
        rest = cmd_state(w, h, vector<string>(tokens.begin() + 1, tokens.end()),
                         out);
    }
    if (!rest.empty()) {
        out.push_back("ERR " + rest);
        return "";
    }
    return rest;
}

int main(void) {
    World world;
    History hist;
    string line;
    bool done = false;
    while (!done && getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        vector<string> out;
        bool quit = false;
        dispatch(world, hist, tokens, out, quit);
        for (size_t i = 0; i < out.size(); i += 1) {
            printf("%s\n", out[i].c_str());
        }
        if (quit) {
            printf("OK BYE\n");
            done = true;
        }
    }
    return 0;
}
