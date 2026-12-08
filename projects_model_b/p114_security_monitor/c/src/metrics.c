#include "common.h"

void met_format_node(const Node *node, int64_t revision, char *buffer, size_t capacity) {
    if (revision >= 0) {
        snprintf(buffer, capacity,
                 "NODE id=%s ip=%s zone=%s kind=%s risk=%lld state=%s alert=%s rev=%lld",
                 node->id, node->ip, node->zone, node->kind, (long long)node->risk,
                 node->state, dom_severity(node->risk, node->state),
                 (long long)revision);
    } else {
        snprintf(buffer, capacity,
                 "NODE id=%s ip=%s zone=%s kind=%s risk=%lld state=%s alert=%s",
                 node->id, node->ip, node->zone, node->kind, (long long)node->risk,
                 node->state, dom_severity(node->risk, node->state));
    }
}

static int64_t met_median(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t met_percentile90(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int index = (90 * count + 99) / 100 - 1;
    return values[index];
}

void met_report(const Node *nodes, int count, int64_t revision) {
    int64_t risks[MAX_NODES];
    int active = 0;
    int64_t critical = 0;
    int64_t high = 0;
    for (int index = 0; index < count; index += 1) {
        if (strcmp(nodes[index].state, "SUPPRESSED") == 0) {
            continue;
        }
        risks[active] = nodes[index].risk;
        active += 1;
        if (nodes[index].risk >= 900) {
            critical += 1;
        } else if (nodes[index].risk >= 750) {
            high += 1;
        }
    }
    for (int index = 1; index < active; index += 1) {
        int64_t value = risks[index];
        int move = index;
        while (move > 0 && risks[move - 1] > value) {
            risks[move] = risks[move - 1];
            move -= 1;
        }
        risks[move] = value;
    }
    int64_t total = 0;
    for (int index = 0; index < active; index += 1) {
        total += risks[index];
    }
    int64_t mean = active == 0 ? 0 : total / active;
    int64_t low = active == 0 ? 0 : risks[0];
    int64_t high_value = active == 0 ? 0 : risks[active - 1];
    printf("REPORT nodes=%d active=%d suppressed=%d critical=%lld high=%lld "
           "mean=%lld median=%lld p90=%lld min=%lld max=%lld rev=%lld\n",
           count, active, count - active, (long long)critical, (long long)high,
           (long long)mean, (long long)met_median(risks, active),
           (long long)met_percentile90(risks, active), (long long)low,
           (long long)high_value, (long long)revision);
}
