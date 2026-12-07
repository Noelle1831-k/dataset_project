#include "common.h"

static int compare_agents(const Agent *left, const Agent *right, const char *order) {
    if (strcmp(order, "score_desc") == 0) {
        if (left->score != right->score) return left->score > right->score ? -1 : 1;
        if (left->kills != right->kills) return left->kills > right->kills ? -1 : 1;
        return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
    }
    if (strcmp(order, "score_asc") == 0) {
        if (left->score != right->score) return left->score < right->score ? -1 : 1;
        return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
    }
    if (strcmp(order, "id_asc") == 0) {
        return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
    }
    if (strcmp(order, "call_asc") == 0) {
        int text = strcmp(left->call, right->call);
        if (text != 0) return text;
        return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
    }
    if (strcmp(order, "threat_desc") == 0) {
        if (left->threat != right->threat) return left->threat > right->threat ? -1 : 1;
        return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
    }
    return 0;
}

StatusCode srch_sort(Agent *agents, int count, const char *order) {
    static const char *const orders[] = {"score_desc", "score_asc", "id_asc", "call_asc", "threat_desc"};
    bool known = false;
    for (int index = 0; index < 5; index++) {
        if (strcmp(order, orders[index]) == 0) known = true;
    }
    if (!known) return ST_BAD_ARG;
    for (int index = 1; index < count; index++) {
        Agent key = agents[index];
        int pos = index - 1;
        while (pos >= 0 && compare_agents(&agents[pos], &key, order) > 0) {
            agents[pos + 1] = agents[pos];
            pos--;
        }
        agents[pos + 1] = key;
    }
    return ST_OK;
}

StatusCode srch_filter(const Registry *registry, const Command *command, LineBuffer *buffer) {
    static const char *const allowed[] = {
        "id", "role", "status", "zone", "min_score", "max_score", "sort", "limit"
    };
    static const char *const roles[] = {"assault", "recon", "support", "heavy"};
    static const char *const statuses[] = {"active", "alert", "critical"};
    static const char *const orders[] = {"score_desc", "score_asc", "id_asc", "call_asc", "threat_desc"};
    StatusCode status = lex_check_keys(command, allowed, 8, NULL, 0);
    if (status != ST_OK) return status;
    bool has_id = false;
    bool has_role = false;
    bool has_status = false;
    bool has_zone = false;
    bool has_min = false;
    bool has_max = false;
    bool has_limit = false;
    bool has_order = false;
    int64_t id = 0;
    int64_t minimum = 0;
    int64_t maximum = 0;
    int64_t limit = 0;
    char role[16];
    char wanted_status[16];
    char zone[NAME_CAP];
    char order[16];
    status = lex_read_opt_int(command, "id", 1, 999999, &id, &has_id);
    if (status != ST_OK) return status;
    status = lex_read_opt_choice(command, "role", roles, 4, role, sizeof(role), &has_role);
    if (status != ST_OK) return status;
    status = lex_read_opt_choice(command, "status", statuses, 3, wanted_status,
                                 sizeof(wanted_status), &has_status);
    if (status != ST_OK) return status;
    status = lex_read_opt_token(command, "zone", true, zone, sizeof(zone), &has_zone);
    if (status != ST_OK) return status;
    status = lex_read_opt_int(command, "min_score", 0, 2000000000, &minimum, &has_min);
    if (status != ST_OK) return status;
    status = lex_read_opt_int(command, "max_score", 0, 2000000000, &maximum, &has_max);
    if (status != ST_OK) return status;
    status = lex_read_opt_int(command, "limit", 0, 1000, &limit, &has_limit);
    if (status != ST_OK) return status;
    status = lex_read_opt_choice(command, "sort", orders, 5, order, sizeof(order), &has_order);
    if (status != ST_OK) return status;
    if (has_min && has_max && minimum > maximum) return ST_BAD_ARG;
    if (!has_order) strcpy(order, "score_desc");
    Agent matched[MAX_AGENTS];
    int matched_count = 0;
    for (int index = 0; index < registry->count; index++) {
        const Agent *agent = &registry->agents[index];
        if (has_id && agent->id != id) continue;
        if (has_role && strcmp(agent->role, role) != 0) continue;
        if (has_status && strcmp(agent->status, wanted_status) != 0) continue;
        if (has_zone && strcmp(agent->zone, zone) != 0) continue;
        if (has_min && agent->score < minimum) continue;
        if (has_max && agent->score > maximum) continue;
        matched[matched_count++] = *agent;
    }
    status = srch_sort(matched, matched_count, order);
    if (status != ST_OK) return status;
    int shown = matched_count;
    if (has_limit && limit < shown) shown = (int)limit;
    char head[OUT_LINE_CAP];
    snprintf(head, sizeof(head), "FILTER count=%d matched=%d", shown, matched_count);
    status = linebuf_add(buffer, head);
    if (status != ST_OK) return status;
    for (int index = 0; index < shown; index++) {
        char line[OUT_LINE_CAP];
        dom_agent_line(&matched[index], line, sizeof(line));
        status = linebuf_add(buffer, line);
        if (status != ST_OK) return status;
    }
    return ST_OK;
}
