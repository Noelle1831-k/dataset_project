#include "app.hpp"

using namespace std;

Body::Body()
    : id(), mass(0), x(0), y(0), vx(0), vy(0) {}

Body::Body(const string &body_id, i64 body_mass, i64 body_x, i64 body_y,
           i64 body_vx, i64 body_vy)
    : id(body_id), mass(body_mass), x(body_x), y(body_y), vx(body_vx), vy(body_vy) {}

i64 Body::speed2() const {
    return vx * vx + vy * vy;
}

i64 Body::energy() const {
    return mass * speed2();
}

Environment::Environment()
    : id(), width(0), height(0), gravity(0), friction(0), tick(0) {}

Environment::Environment(const string &env_id, i64 env_width, i64 env_height,
                         i64 env_gravity, i64 env_friction)
    : id(env_id), width(env_width), height(env_height), gravity(env_gravity),
      friction(env_friction), tick(0) {}

Environment *get_env(App &app, const string &env_id) {
    auto found = app.environments.find(env_id);
    if (found == app.environments.end()) {
        return nullptr;
    }
    return &found->second;
}

Body *get_body(Environment &env, const string &body_id) {
    for (Body &body : env.bodies) {
        if (body.id == body_id) {
            return &body;
        }
    }
    return nullptr;
}

void add_body(Environment &env, const Body &body) {
    env.bodies.push_back(body);
}

bool remove_body(Environment &env, const string &body_id) {
    for (size_t index = 0; index < env.bodies.size(); index += 1) {
        if (env.bodies[index].id == body_id) {
            env.bodies.erase(env.bodies.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

Snapshot snapshot_environment(const Environment &env) {
    Snapshot snapshot;
    snapshot.tick = env.tick;
    snapshot.bodies = env.bodies;
    return snapshot;
}

void restore_environment(Environment &env, const Snapshot &snapshot) {
    env.tick = snapshot.tick;
    env.bodies = snapshot.bodies;
}
