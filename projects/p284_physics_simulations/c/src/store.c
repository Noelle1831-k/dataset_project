#include "app.h"

void app_init(App *app) {
    app->envs = (Environment *)calloc(MAX_ENVS, sizeof(Environment));
    app->env_count = 0;
}

void free_snapshot(Snapshot *snapshot) {
    free(snapshot->bodies);
    snapshot->bodies = NULL;
    snapshot->body_count = 0;
}

void free_environment(Environment *env) {
    for (int index = 0; index < env->history_count; index += 1) {
        free_snapshot(&env->history[index]);
    }
    env->history_count = 0;
    env->body_count = 0;
}

void app_free(App *app) {
    if (app->envs == NULL) {
        return;
    }
    for (int index = 0; index < app->env_count; index += 1) {
        free_environment(&app->envs[index]);
    }
    free(app->envs);
    app->envs = NULL;
    app->env_count = 0;
}

Environment *get_env(App *app, const char *env_id) {
    for (int index = 0; index < app->env_count; index += 1) {
        if (strcmp(app->envs[index].id, env_id) == 0) {
            return &app->envs[index];
        }
    }
    return NULL;
}

Body *get_body(Environment *env, const char *body_id) {
    for (int index = 0; index < env->body_count; index += 1) {
        if (strcmp(env->bodies[index].id, body_id) == 0) {
            return &env->bodies[index];
        }
    }
    return NULL;
}

int add_body(Environment *env, Body body) {
    if (env->body_count >= MAX_BODIES) {
        return 1;
    }
    env->bodies[env->body_count] = body;
    env->body_count += 1;
    return 0;
}

int remove_body(Environment *env, const char *body_id) {
    for (int index = 0; index < env->body_count; index += 1) {
        if (strcmp(env->bodies[index].id, body_id) == 0) {
            int remaining = env->body_count - index - 1;
            if (remaining > 0) {
                memmove(&env->bodies[index], &env->bodies[index + 1],
                        (size_t)remaining * sizeof(Body));
            }
            env->body_count -= 1;
            return 0;
        }
    }
    return 1;
}

int snapshot_environment(Environment *env, Snapshot *snapshot) {
    snapshot->tick = env->tick;
    snapshot->body_count = env->body_count;
    snapshot->bodies = NULL;
    if (env->body_count == 0) {
        return 0;
    }
    Body *bodies = (Body *)malloc(sizeof(Body) * (size_t)env->body_count);
    if (bodies == NULL) {
        return 1;
    }
    memcpy(bodies, env->bodies, sizeof(Body) * (size_t)env->body_count);
    snapshot->bodies = bodies;
    return 0;
}

void restore_environment(Environment *env, const Snapshot *snapshot) {
    env->tick = snapshot->tick;
    env->body_count = snapshot->body_count;
    if (snapshot->body_count > 0) {
        memcpy(env->bodies, snapshot->bodies, sizeof(Body) *
               (size_t)snapshot->body_count);
    }
}
