#include "app.h"

void query_resources(Kingdom *k) {
    printf("RES gold=%d food=%d wood=%d\n", k->gold, k->food, k->wood);
}

void query_army(Kingdom *k) {
    printf("ARMY infantry=%d archer=%d cavalry=%d total=%d power=%d cap=%d defense=%d\n",
           k->infantry, k->archer, k->cavalry, army_total(k),
           combat_power(k), army_cap(k), wall_defense(k));
}

void query_buildings(Kingdom *k) {
    printf("BUILD farm=%d mine=%d barracks=%d wall=%d\n",
           k->farm, k->mine, k->barracks, k->wall);
}

void query_state(Kingdom *k) {
    printf("STATE gold=%d food=%d wood=%d tick=%d farm=%d mine=%d barracks=%d wall=%d",
           k->gold, k->food, k->wood, k->tick,
           k->farm, k->mine, k->barracks, k->wall);
    printf(" infantry=%d archer=%d cavalry=%d conquered=%d\n",
           k->infantry, k->archer, k->cavalry, conquered_total(k));
}

void query_target(Kingdom *k, int target_id) {
    Target *found = find_target(k, target_id);
    const char *status;
    if (found == NULL) {
        printf("ERR ID\n");
        return;
    }
    status = found->conquered ? "conquered" : "free";
    printf("TARGET id=%d name=%s defense=%d loot=%d status=%s\n",
           found->id, found->name, found->defense, found->loot, status);
}

void query_dispatch(Kingdom *k, char tokens[][MAX_TOKEN], int count) {
    char topic[MAX_TOKEN];
    int target_id;
    if (count == 2) {
        lower_token(tokens[1], topic, MAX_TOKEN);
        if (strcmp(topic, "res") == 0) {
            query_resources(k);
        } else if (strcmp(topic, "army") == 0) {
            query_army(k);
        } else if (strcmp(topic, "build") == 0) {
            query_buildings(k);
        } else if (strcmp(topic, "state") == 0) {
            query_state(k);
        } else {
            printf("ERR ARG\n");
        }
        return;
    }
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    lower_token(tokens[1], topic, MAX_TOKEN);
    if (strcmp(topic, "target") != 0) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(tokens[2], 1, TARGET_COUNT, &target_id)) {
        printf("ERR ARG\n");
        return;
    }
    query_target(k, target_id);
}
