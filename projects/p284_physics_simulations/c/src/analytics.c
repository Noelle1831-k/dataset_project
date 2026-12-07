#include "app.h"

const char *handle_stats(char tokens[][TOKEN_SIZE], int count, App *app,
                         TextBuffer *out) {
    if (count != 1) {
        return "SYNTAX";
    }
    char env_id[ID_SIZE];
    const char *error = parse_id(tokens[0], env_id);
    if (error != NULL) {
        return error;
    }
    Environment *env = get_env(app, env_id);
    if (env == NULL) {
        return "NO_ENV";
    }
    long long total_mass = 0;
    long long total_energy = 0;
    long long momentum_x = 0;
    long long momentum_y = 0;
    long long total_speed2 = 0;
    long long max_x = 0;
    long long min_y = 0;
    int count_bodies = 0;
    for (int index = 0; index < env->body_count; index += 1) {
        Body *body = &env->bodies[index];
        long long speed2 = body->vx * body->vx + body->vy * body->vy;
        total_mass += body->mass;
        total_energy += body->mass * speed2;
        momentum_x += body->mass * body->vx;
        momentum_y += body->mass * body->vy;
        total_speed2 += speed2;
        if (count_bodies == 0 || body->x > max_x) {
            max_x = body->x;
        }
        if (count_bodies == 0 || body->y < min_y) {
            min_y = body->y;
        }
        count_bodies += 1;
    }
    long long average = count_bodies > 0 ? total_speed2 / count_bodies : 0;
    buffer_line(out, "STATS %s %d %lld %lld %lld %lld %lld %lld %lld %lld",
                env->id, count_bodies, total_mass, total_energy, momentum_x,
                momentum_y, average, max_x, min_y, env->tick);
    return NULL;
}
