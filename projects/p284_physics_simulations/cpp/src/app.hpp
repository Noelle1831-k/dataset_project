#pragma once

#include <cctype>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

using i64 = long long;

struct Body {
    std::string id;
    i64 mass;
    i64 x;
    i64 y;
    i64 vx;
    i64 vy;
    Body();
    Body(const std::string &body_id, i64 body_mass, i64 body_x, i64 body_y,
         i64 body_vx, i64 body_vy);
    i64 speed2() const;
    i64 energy() const;
};

struct Snapshot {
    i64 tick;
    std::vector<Body> bodies;
};

struct Environment {
    std::string id;
    i64 width;
    i64 height;
    i64 gravity;
    i64 friction;
    i64 tick;
    std::vector<Body> bodies;
    std::vector<Snapshot> history;
    Environment();
    Environment(const std::string &env_id, i64 env_width, i64 env_height,
                i64 env_gravity, i64 env_friction);
};

struct App {
    std::map<std::string, Environment> environments;
};

struct ParseError {
    std::string code;
    explicit ParseError(const std::string &error_code) : code(error_code) {}
};

struct EnvArgs {
    std::string env_id;
    i64 width;
    i64 height;
    i64 gravity;
    i64 friction;
};

struct BodyArgs {
    std::string body_id;
    i64 mass;
    i64 x;
    i64 y;
    i64 vx;
    i64 vy;
};

struct Reflection {
    i64 position;
    int direction;
};

std::vector<std::string> split_tokens(const std::string &line);
i64 parse_int(const std::string &text, i64 low, i64 high);
std::string parse_id(const std::string &text);
void require_count(const std::vector<std::string> &tokens, std::size_t expected);
EnvArgs parse_env_args(const std::vector<std::string> &tokens);
BodyArgs parse_body_args(const std::vector<std::string> &tokens,
                         const Environment &env);

Environment *get_env(App &app, const std::string &env_id);
Body *get_body(Environment &env, const std::string &body_id);
void add_body(Environment &env, const Body &body);
bool remove_body(Environment &env, const std::string &body_id);
Snapshot snapshot_environment(const Environment &env);
void restore_environment(Environment &env, const Snapshot &snapshot);

std::string handle_env_create(const std::vector<std::string> &tokens, App &app);
std::string handle_env_delete(const std::vector<std::string> &tokens, App &app);
std::string handle_env_show(const std::vector<std::string> &tokens, App &app);
std::string handle_body(const std::vector<std::string> &tokens, App &app,
                        const std::string &subcommand);
std::string handle_step(const std::vector<std::string> &tokens, App &app);
i64 friction_velocity(i64 vx, i64 friction);
Reflection reflect_position(i64 value, i64 limit);
void advance_body(Body &body, const Environment &env);

void record_history(Environment &env);
void undo_history(Environment &env, i64 count);
std::string handle_undo(const std::vector<std::string> &tokens, App &app);

std::string body_row(const Body &body);
std::string handle_query(const std::vector<std::string> &tokens, App &app,
                         const std::string &mode);

std::string handle_rank(const std::vector<std::string> &tokens, App &app);
std::string handle_stats(const std::vector<std::string> &tokens, App &app);
