#include "app.hpp"

#include <string>

using namespace std;

struct Metrics {
    i64 count;
    i64 total_mass;
    i64 total_energy;
    i64 momentum_x;
    i64 momentum_y;
    i64 average;
    i64 max_x;
    i64 min_y;
};

static Metrics collect_metrics(const Environment &env) {
    Metrics metrics{0, 0, 0, 0, 0, 0, 0, 0};
    for (const Body &body : env.bodies) {
        i64 speed2 = body.speed2();
        metrics.total_mass += body.mass;
        metrics.total_energy += body.mass * speed2;
        metrics.momentum_x += body.mass * body.vx;
        metrics.momentum_y += body.mass * body.vy;
        if (metrics.count == 0 || body.x > metrics.max_x) {
            metrics.max_x = body.x;
        }
        if (metrics.count == 0 || body.y < metrics.min_y) {
            metrics.min_y = body.y;
        }
        metrics.count += 1;
    }
    if (metrics.count > 0) {
        metrics.average = 0;
        for (const Body &body : env.bodies) {
            metrics.average += body.speed2();
        }
        metrics.average /= metrics.count;
    }
    return metrics;
}

string handle_stats(const vector<string> &tokens, App &app) {
    if (tokens.size() != 1) {
        throw ParseError("SYNTAX");
    }
    Environment *env = get_env(app, parse_id(tokens[0]));
    if (env == nullptr) {
        throw ParseError("NO_ENV");
    }
    Metrics metrics = collect_metrics(*env);
    return "STATS " + env->id + " " + to_string(metrics.count) + " " +
        to_string(metrics.total_mass) + " " + to_string(metrics.total_energy) +
        " " + to_string(metrics.momentum_x) + " " +
        to_string(metrics.momentum_y) + " " + to_string(metrics.average) + " " +
        to_string(metrics.max_x) + " " + to_string(metrics.min_y) + " " +
        to_string(env->tick);
}
