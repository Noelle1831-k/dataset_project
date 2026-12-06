#include "app.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

static void print_task(const Task *task) {
    printf("TASK %s %s %s %d %d %s %s\n", task->ident, status_name(task->status),
           task->skill, task->duration, task->priority,
           task->dep[0] == '\0' ? "-" : task->dep,
           task->member[0] == '\0' ? "-" : task->member);
}

static void print_member(const Member *member) {
    printf("MEMBER %s %s %d %s %s %d\n", member->ident, member->skill, member->rate,
           member->busy ? "BUSY" : "IDLE",
           member->task[0] == '\0' ? "-" : member->task,
           member->completed);
}

static const char *query_task(Store *store, const char *ident) {
    Task *task = store_find_task(store, ident);
    if (task == NULL) {
        return "NOTFOUND";
    }
    print_task(task);
    return NULL;
}

static const char *query_member(Store *store, const char *ident) {
    Member *member = store_find_member(store, ident);
    if (member == NULL) {
        return "NOTFOUND";
    }
    print_member(member);
    return NULL;
}

static const char *query_list(Store *store) {
    printf("LIST %d\n", store->task_count);
    int index = 0;
    while (index < store->task_count) {
        print_task(&store->tasks[index]);
        index += 1;
    }
    return NULL;
}

static const char *query_ready(Store *store) {
    int count = 0;
    int index = 0;
    while (index < store->task_count) {
        Task *task = &store->tasks[index];
        if (task->status == STATUS_PENDING && task->member[0] == '\0' && store_dep_done(store, task)) {
            count += 1;
        }
        index += 1;
    }
    printf("READY %d", count);
    index = 0;
    while (index < store->task_count) {
        Task *task = &store->tasks[index];
        if (task->status == STATUS_PENDING && task->member[0] == '\0' && store_dep_done(store, task)) {
            printf(" %s", task->ident);
        }
        index += 1;
    }
    printf("\n");
    return NULL;
}

static const char *query_budget(Store *store) {
    printf("BUDGET %lld %lld\n", store_remaining(store), store->spent);
    return NULL;
}

const char *query_dispatch(Store *store, char **args, int nargs) {
    if (nargs == 0) {
        return "SYNTAX";
    }
    if (strcmp(args[0], "TASK") == 0) {
        if (nargs != 2) {
            return "SYNTAX";
        }
        return query_task(store, args[1]);
    }
    if (strcmp(args[0], "MEMBER") == 0) {
        if (nargs != 2) {
            return "SYNTAX";
        }
        return query_member(store, args[1]);
    }
    if (strcmp(args[0], "LIST") == 0) {
        if (nargs != 1) {
            return "SYNTAX";
        }
        return query_list(store);
    }
    if (strcmp(args[0], "READY") == 0) {
        if (nargs != 1) {
            return "SYNTAX";
        }
        return query_ready(store);
    }
    if (strcmp(args[0], "BUDGET") == 0) {
        if (nargs != 1) {
            return "SYNTAX";
        }
        return query_budget(store);
    }
    return "SYNTAX";
}
