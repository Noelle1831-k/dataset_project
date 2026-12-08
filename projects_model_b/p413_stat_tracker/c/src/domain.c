#include "common.h"

static const char *const SPORTS[] = {"soccer", "basketball", "hockey"};
static const char *const ROLES[] = {"forward", "guard", "goalie",
                                    "midfielder", "center", "winger"};

static bool dom_contains(const char *const *values, int count, const char *raw)
{
    int index;
    if (raw == NULL) {
        return false;
    }
    for (index = 0; index < count; ++index) {
        if (strcmp(values[index], raw) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_valid_sport(const char *sport)
{
    return dom_contains(SPORTS, 3, sport);
}

bool dom_valid_role(const char *role)
{
    return dom_contains(ROLES, 6, role);
}

int64_t dom_score(const Player *player)
{
    return player->goals * 5 + player->assists * 3 + player->saves * 2;
}

int64_t dom_metric(const Player *player, const char *metric)
{
    if (strcmp(metric, "score") == 0) {
        return dom_score(player);
    }
    if (strcmp(metric, "goals") == 0) {
        return player->goals;
    }
    if (strcmp(metric, "assists") == 0) {
        return player->assists;
    }
    if (strcmp(metric, "saves") == 0) {
        return player->saves;
    }
    return 0;
}

void dom_make_player(Player *player, const char *pid, const char *name,
                     const char *sport, const char *role)
{
    memset(player, 0, sizeof(*player));
    strcpy(player->pid, pid);
    strcpy(player->name, name);
    strcpy(player->sport, sport);
    strcpy(player->role, role);
}
