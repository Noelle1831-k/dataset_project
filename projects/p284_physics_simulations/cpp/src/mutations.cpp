#include "app.hpp"

#include <cstdlib>
#include <string>

using namespace std;

const size_t MAX_BODIES = 200;

static Environment *load_for_body(const vector<string> &tokens, App &app,
                                 size_t expected) {
    if (tokens.empty()) {
        throw ParseError("SYNTAX");
    }
    Environment *env = get_env(app, parse_id(tokens[0]));
    if (env == nullptr) {
        throw ParseError("NO_ENV");
    }
    require_count(tokens, expected);
    return env;
}

string handle_env_create(const vector<string> &tokens, App &app) {
    EnvArgs args = parse_env_args(tokens);
    if (get_env(app, args.env_id) != nullptr) {
        throw ParseError("ENV_EXISTS");
    }
    app.environments.emplace(args.env_id, Environment(args.env_id, args.width,
        args.height, args.gravity, args.friction));
    return "OK ENV_CREATE " + args.env_id;
}

string handle_env_delete(const vector<string> &tokens, App &app) {
    if (tokens.size() != 1) {
        throw ParseError("SYNTAX");
    }
    string env_id = parse_id(tokens[0]);
    Environment *env = get_env(app, env_id);
    if (env == nullptr) {
        throw ParseError("NO_ENV");
    }
    i64 count = static_cast<i64>(env->bodies.size());
    app.environments.erase(env_id);
    return "OK ENV_DELETE " + env_id + " " + to_string(count);
}

string handle_env_show(const vector<string> &tokens, App &app) {
    if (tokens.size() != 1) {
        throw ParseError("SYNTAX");
    }
    Environment *env = get_env(app, parse_id(tokens[0]));
    if (env == nullptr) {
        throw ParseError("NO_ENV");
    }
    return "ENV " + env->id + " " + to_string(env->width) + " " +
        to_string(env->height) + " " + to_string(env->gravity) + " " +
        to_string(env->friction) + " " + to_string(env->bodies.size()) + " " +
        to_string(env->tick);
}

static string body_add(const vector<string> &tokens, App &app) {
    Environment *env = load_for_body(tokens, app, 7);
    BodyArgs args = parse_body_args(tokens, *env);
    if (env->bodies.size() >= MAX_BODIES) {
        throw ParseError("CAPACITY");
    }
    if (get_body(*env, args.body_id) != nullptr) {
        throw ParseError("BODY_EXISTS");
    }
    record_history(*env);
    add_body(*env, Body(args.body_id, args.mass, args.x, args.y, args.vx, args.vy));
    return "OK BODY_ADD " + env->id + " " + args.body_id;
}

static string body_set(const vector<string> &tokens, App &app) {
    Environment *env = load_for_body(tokens, app, 7);
    BodyArgs args = parse_body_args(tokens, *env);
    Body *body = get_body(*env, args.body_id);
    if (body == nullptr) {
        throw ParseError("NO_BODY");
    }
    record_history(*env);
    body->mass = args.mass;
    body->x = args.x;
    body->y = args.y;
    body->vx = args.vx;
    body->vy = args.vy;
    return "OK BODY_SET " + env->id + " " + args.body_id;
}

static string body_del(const vector<string> &tokens, App &app) {
    Environment *env = load_for_body(tokens, app, 2);
    string body_id = parse_id(tokens[1]);
    if (get_body(*env, body_id) == nullptr) {
        throw ParseError("NO_BODY");
    }
    record_history(*env);
    remove_body(*env, body_id);
    return "OK BODY_DEL " + env->id + " " + body_id;
}

i64 friction_velocity(i64 vx, i64 friction) {
    if (vx == 0) {
        return 0;
    }
    i64 magnitude = vx < 0 ? -vx : vx;
    i64 scaled = (magnitude * (10000 - friction)) / 10000;
    return vx > 0 ? scaled : -scaled;
}

Reflection reflect_position(i64 value, i64 limit) {
    if (value >= 0 && value <= limit) {
        return Reflection{value, 1};
    }
    bool negative = value < 0;
    if (negative) {
        value = -value;
    }
    i64 period = 2 * limit;
    i64 quotient = value / period;
    i64 remainder = value % period;
    i64 position = 0;
    i64 flips = 0;
    if (remainder == 0) {
        flips = 2 * quotient - 1;
    } else if (remainder <= limit) {
        position = remainder;
        flips = 2 * quotient;
    } else {
        position = period - remainder;
        flips = 2 * quotient + 1;
    }
    if (negative) {
        flips += 1;
    }
    int direction = (flips % 2 == 1) ? -1 : 1;
    return Reflection{position, direction};
}

void advance_body(Body &body, const Environment &env) {
    body.vy += env.gravity;
    body.vx = friction_velocity(body.vx, env.friction);
    body.x += body.vx;
    body.y += body.vy;
    Reflection sx = reflect_position(body.x, env.width);
    Reflection sy = reflect_position(body.y, env.height);
    body.x = sx.position;
    body.y = sy.position;
    if (sx.direction < 0) {
        body.vx = -body.vx;
    }
    if (sy.direction < 0) {
        body.vy = -body.vy;
    }
}

string handle_step(const vector<string> &tokens, App &app) {
    if (tokens.size() != 2) {
        throw ParseError("SYNTAX");
    }
    Environment *env = get_env(app, parse_id(tokens[0]));
    if (env == nullptr) {
        throw ParseError("NO_ENV");
    }
    i64 ticks = parse_int(tokens[1], 1, 1000);
    record_history(*env);
    for (i64 step = 0; step < ticks; step += 1) {
        for (Body &body : env->bodies) {
            advance_body(body, *env);
        }
        env->tick += 1;
    }
    return "OK STEP " + env->id + " " + to_string(env->tick);
}

string handle_body(const vector<string> &tokens, App &app,
                   const string &subcommand) {
    if (subcommand == "ADD") {
        return body_add(tokens, app);
    }
    if (subcommand == "SET") {
        return body_set(tokens, app);
    }
    if (subcommand == "DEL") {
        return body_del(tokens, app);
    }
    throw ParseError("UNKNOWN");
}
