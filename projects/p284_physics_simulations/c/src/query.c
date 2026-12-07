#include "app.h"

static int sort_order = 0;

static void append_row(TextBuffer *out, const Body *body) {
    long long speed2 = body->vx * body->vx + body->vy * body->vy;
    long long energy = body->mass * speed2;
    buffer_line(out, "ROW %s %lld %lld %lld %lld %lld %lld %lld", body->id,
                body->mass, body->x, body->y, body->vx, body->vy, speed2,
                energy);
}

static int compare_bodies(const void *left_ptr, const void *right_ptr) {
    const Body *left = (const Body *)left_ptr;
    const Body *right = (const Body *)right_ptr;
    if (sort_order == 1 && left->x != right->x) {
        return left->x < right->x ? -1 : 1;
    }
    if (sort_order == 2 && left->y != right->y) {
        return left->y < right->y ? -1 : 1;
    }
    long long left_speed = left->vx * left->vx + left->vy * left->vy;
    long long right_speed = right->vx * right->vx + right->vy * right->vy;
    if (sort_order == 3 && left_speed != right_speed) {
        return left_speed > right_speed ? -1 : 1;
    }
    if (sort_order == 4) {
        long long left_energy = left->mass * left_speed;
        long long right_energy = right->mass * right_speed;
        if (left_energy != right_energy) {
            return left_energy > right_energy ? -1 : 1;
        }
    }
    return strcmp(left->id, right->id);
}

static const char *find_env_for_query(char tokens[][TOKEN_SIZE], int count,
                                      App *app, int expected,
                                      Environment **out) {
    if (count != expected) {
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
    *out = env;
    return NULL;
}

static const char *query_body(char tokens[][TOKEN_SIZE], int count, App *app,
                              TextBuffer *out) {
    Environment *env = NULL;
    const char *error = find_env_for_query(tokens, count, app, 2, &env);
    if (error != NULL) {
        return error;
    }
    char body_id[ID_SIZE];
    error = parse_id(tokens[1], body_id);
    if (error != NULL) {
        return error;
    }
    Body *body = get_body(env, body_id);
    if (body == NULL) {
        return "NO_BODY";
    }
    append_row(out, body);
    return NULL;
}

static const char *query_list(char tokens[][TOKEN_SIZE], int count, App *app,
                              TextBuffer *out) {
    Environment *env = NULL;
    const char *error = find_env_for_query(tokens, count, app, 3, &env);
    if (error != NULL) {
        return error;
    }
    if (strcmp(tokens[1], "id") == 0) {
        sort_order = 0;
    } else if (strcmp(tokens[1], "x") == 0) {
        sort_order = 1;
    } else if (strcmp(tokens[1], "y") == 0) {
        sort_order = 2;
    } else if (strcmp(tokens[1], "speed") == 0) {
        sort_order = 3;
    } else if (strcmp(tokens[1], "energy") == 0) {
        sort_order = 4;
    } else {
        return "SYNTAX";
    }
    long long limit;
    error = parse_i64(tokens[2], 1, 200, &limit);
    if (error != NULL) {
        return error;
    }
    int written = 0;
    if (env->body_count > 0) {
        Body *copy = (Body *)malloc(sizeof(Body) * (size_t)env->body_count);
        if (copy == NULL) {
            return "MEMORY";
        }
        memcpy(copy, env->bodies, sizeof(Body) * (size_t)env->body_count);
        qsort(copy, (size_t)env->body_count, sizeof(Body), compare_bodies);
        for (int index = 0; index < env->body_count && index < limit; index += 1) {
            append_row(out, &copy[index]);
            written += 1;
        }
        free(copy);
    }
    buffer_line(out, "END %d", written);
    return NULL;
}

static const char *query_range(char tokens[][TOKEN_SIZE], int count, App *app,
                               TextBuffer *out) {
    Environment *env = NULL;
    const char *error = find_env_for_query(tokens, count, app, 3, &env);
    if (error != NULL) {
        return error;
    }
    long long low;
    long long high;
    error = parse_i64(tokens[1], -1000000, 1000000, &low);
    if (error != NULL) {
        return error;
    }
    error = parse_i64(tokens[2], -1000000, 1000000, &high);
    if (error != NULL) {
        return error;
    }
    if (low > high) {
        return "RANGE";
    }
    sort_order = 1;
    int written = 0;
    for (int index = 0; index < env->body_count; index += 1) {
        if (low <= env->bodies[index].x && env->bodies[index].x <= high) {
            written += 1;
        }
    }
    if (written > 0) {
        Body *matches = (Body *)malloc(sizeof(Body) * (size_t)written);
        if (matches == NULL) {
            return "MEMORY";
        }
        int used = 0;
        for (int index = 0; index < env->body_count; index += 1) {
            if (low <= env->bodies[index].x && env->bodies[index].x <= high) {
                matches[used] = env->bodies[index];
                used += 1;
            }
        }
        qsort(matches, (size_t)written, sizeof(Body), compare_bodies);
        for (int index = 0; index < written; index += 1) {
            append_row(out, &matches[index]);
        }
        free(matches);
    }
    buffer_line(out, "END %d", written);
    return NULL;
}

const char *handle_query(char tokens[][TOKEN_SIZE], int count, const char *mode,
                         App *app, TextBuffer *out) {
    if (strcmp(mode, "BODY") == 0) {
        return query_body(tokens, count, app, out);
    }
    if (strcmp(mode, "LIST") == 0) {
        return query_list(tokens, count, app, out);
    }
    if (strcmp(mode, "RANGE") == 0) {
        return query_range(tokens, count, app, out);
    }
    return "UNKNOWN";
}
