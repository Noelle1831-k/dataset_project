#include "app.h"

static const char *load_body_env(char tokens[][TOKEN_SIZE], int count, App *app,
                                 int expected, Environment **out) {
    if (count < 1) {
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
    if (count != expected) {
        return "SYNTAX";
    }
    *out = env;
    return NULL;
}

const char *handle_env_create(char tokens[][TOKEN_SIZE], int count, App *app,
                              TextBuffer *out) {
    EnvArgs args;
    const char *error = parse_env_args(tokens, count, &args);
    if (error != NULL) {
        return error;
    }
    if (get_env(app, args.env_id) != NULL) {
        return "ENV_EXISTS";
    }
    if (app->env_count >= MAX_ENVS) {
        return "CAPACITY";
    }
    Environment *env = &app->envs[app->env_count];
    memset(env, 0, sizeof(Environment));
    memcpy(env->id, args.env_id, ID_SIZE);
    env->width = args.width;
    env->height = args.height;
    env->gravity = args.gravity;
    env->friction = args.friction;
    env->tick = 0;
    env->body_count = 0;
    env->history_count = 0;
    app->env_count += 1;
    buffer_line(out, "OK ENV_CREATE %s", env->id);
    return NULL;
}

const char *handle_env_delete(char tokens[][TOKEN_SIZE], int count, App *app,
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
    int bodies = env->body_count;
    free_environment(env);
    int index = (int)(env - app->envs);
    int remaining = app->env_count - index - 1;
    if (remaining > 0) {
        memmove(&app->envs[index], &app->envs[index + 1],
                (size_t)remaining * sizeof(Environment));
    }
    app->env_count -= 1;
    buffer_line(out, "OK ENV_DELETE %s %d", env_id, bodies);
    return NULL;
}

const char *handle_env_show(char tokens[][TOKEN_SIZE], int count, App *app,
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
    buffer_line(out, "ENV %s %lld %lld %lld %lld %d %lld", env->id,
                env->width, env->height, env->gravity, env->friction,
                env->body_count, env->tick);
    return NULL;
}

static const char *body_add(char tokens[][TOKEN_SIZE], int count, App *app,
                            TextBuffer *out) {
    Environment *env = NULL;
    const char *error = load_body_env(tokens, count, app, 7, &env);
    if (error != NULL) {
        return error;
    }
    if (env->body_count >= MAX_BODIES) {
        return "CAPACITY";
    }
    BodyArgs args;
    error = parse_body_args(tokens, count, env, &args);
    if (error != NULL) {
        return error;
    }
    if (get_body(env, args.body_id) != NULL) {
        return "BODY_EXISTS";
    }
    if (record_history(env) != 0) {
        return "MEMORY";
    }
    Body body;
    memcpy(body.id, args.body_id, ID_SIZE);
    body.mass = args.mass;
    body.x = args.x;
    body.y = args.y;
    body.vx = args.vx;
    body.vy = args.vy;
    add_body(env, body);
    buffer_line(out, "OK BODY_ADD %s %s", env->id, body.id);
    return NULL;
}

static const char *body_set(char tokens[][TOKEN_SIZE], int count, App *app,
                            TextBuffer *out) {
    Environment *env = NULL;
    const char *error = load_body_env(tokens, count, app, 7, &env);
    if (error != NULL) {
        return error;
    }
    BodyArgs args;
    error = parse_body_args(tokens, count, env, &args);
    if (error != NULL) {
        return error;
    }
    Body *body = get_body(env, args.body_id);
    if (body == NULL) {
        return "NO_BODY";
    }
    if (record_history(env) != 0) {
        return "MEMORY";
    }
    body->mass = args.mass;
    body->x = args.x;
    body->y = args.y;
    body->vx = args.vx;
    body->vy = args.vy;
    buffer_line(out, "OK BODY_SET %s %s", env->id, body->id);
    return NULL;
}

static const char *body_del(char tokens[][TOKEN_SIZE], int count, App *app,
                            TextBuffer *out) {
    Environment *env = NULL;
    const char *error = load_body_env(tokens, count, app, 2, &env);
    if (error != NULL) {
        return error;
    }
    char body_id[ID_SIZE];
    error = parse_id(tokens[1], body_id);
    if (error != NULL) {
        return error;
    }
    if (get_body(env, body_id) == NULL) {
        return "NO_BODY";
    }
    if (record_history(env) != 0) {
        return "MEMORY";
    }
    remove_body(env, body_id);
    buffer_line(out, "OK BODY_DEL %s %s", env->id, body_id);
    return NULL;
}

long long friction_velocity(long long vx, long long friction) {
    if (vx == 0) {
        return 0;
    }
    long long magnitude = vx < 0 ? -vx : vx;
    long long scaled = (magnitude * (10000 - friction)) / 10000;
    return vx > 0 ? scaled : -scaled;
}

Reflection reflect_position(long long value, long long limit) {
    Reflection result;
    if (value >= 0 && value <= limit) {
        result.position = value;
        result.direction = 1;
        return result;
    }
    bool negative = value < 0;
    if (negative) {
        value = -value;
    }
    long long period = 2 * limit;
    long long quotient = value / period;
    long long remainder = value % period;
    long long position = 0;
    long long flips = 0;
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
    result.position = position;
    result.direction = (flips % 2 == 1) ? -1 : 1;
    return result;
}

void advance_body(Body *body, const Environment *env) {
    body->vy += env->gravity;
    body->vx = friction_velocity(body->vx, env->friction);
    body->x += body->vx;
    body->y += body->vy;
    Reflection sx = reflect_position(body->x, env->width);
    Reflection sy = reflect_position(body->y, env->height);
    body->x = sx.position;
    body->y = sy.position;
    if (sx.direction < 0) {
        body->vx = -body->vx;
    }
    if (sy.direction < 0) {
        body->vy = -body->vy;
    }
}

const char *handle_step(char tokens[][TOKEN_SIZE], int count, App *app,
                        TextBuffer *out) {
    if (count != 2) {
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
    long long ticks;
    error = parse_i64(tokens[1], 1, 1000, &ticks);
    if (error != NULL) {
        return error;
    }
    if (record_history(env) != 0) {
        return "MEMORY";
    }
    for (long long step = 0; step < ticks; step += 1) {
        for (int index = 0; index < env->body_count; index += 1) {
            advance_body(&env->bodies[index], env);
        }
        env->tick += 1;
    }
    buffer_line(out, "OK STEP %s %lld", env->id, env->tick);
    return NULL;
}

const char *handle_body(char tokens[][TOKEN_SIZE], int count,
                        const char *action, App *app, TextBuffer *out) {
    if (strcmp(action, "ADD") == 0) {
        return body_add(tokens, count, app, out);
    }
    if (strcmp(action, "SET") == 0) {
        return body_set(tokens, count, app, out);
    }
    if (strcmp(action, "DEL") == 0) {
        return body_del(tokens, count, app, out);
    }
    return "UNKNOWN";
}
