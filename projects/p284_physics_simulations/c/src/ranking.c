#include "app.h"

static int rank_metric = 0;

static long long metric_score(const Body *body) {
    long long speed2 = body->vx * body->vx + body->vy * body->vy;
    if (rank_metric == 0) {
        return body->mass * speed2;
    }
    if (rank_metric == 1) {
        return body->mass;
    }
    return speed2;
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Body *left = (const Body *)left_ptr;
    const Body *right = (const Body *)right_ptr;
    long long left_score = metric_score(left);
    long long right_score = metric_score(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

const char *handle_rank(char tokens[][TOKEN_SIZE], int count, App *app,
                        TextBuffer *out) {
    if (count != 3) {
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
    if (strcmp(tokens[1], "energy") == 0) {
        rank_metric = 0;
    } else if (strcmp(tokens[1], "mass") == 0) {
        rank_metric = 1;
    } else if (strcmp(tokens[1], "speed") == 0) {
        rank_metric = 2;
    } else {
        return "SYNTAX";
    }
    long long limit;
    error = parse_i64(tokens[2], 1, 200, &limit);
    if (error != NULL) {
        return error;
    }
    int wanted = env->body_count;
    if (wanted > limit) {
        wanted = (int)limit;
    }
    if (env->body_count > 0) {
        Body *copy = (Body *)malloc(sizeof(Body) * (size_t)env->body_count);
        if (copy == NULL) {
            return "MEMORY";
        }
        memcpy(copy, env->bodies, sizeof(Body) * (size_t)env->body_count);
        qsort(copy, (size_t)env->body_count, sizeof(Body), compare_rank);
        for (int index = 0; index < wanted; index += 1) {
            buffer_line(out, "RANK %d %s %lld", index + 1, copy[index].id,
                        metric_score(&copy[index]));
        }
        free(copy);
    }
    buffer_line(out, "END %d", wanted);
    return NULL;
}
