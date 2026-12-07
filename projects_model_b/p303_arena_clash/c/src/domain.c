#include "common.h"

void dom_build_player(DomPlayer *out, const char *pid, const char *hero,
                      const char *team, int attack, int defense)
{
    int attack_bonus = strcmp(hero, "blade") == 0 ? 2 : 0;
    int defense_bonus = strcmp(hero, "guard") == 0 ? 2 : 0;
    int health_bonus = strcmp(hero, "scout") == 0 ? 10 : 0;

    memset(out, 0, sizeof(*out));
    snprintf(out->pid, sizeof(out->pid), "%s", pid);
    snprintf(out->hero, sizeof(out->hero), "%s", hero);
    snprintf(out->team, sizeof(out->team), "%s", team);
    out->attack = attack + attack_bonus;
    out->defense = defense + defense_bonus;
    out->max_hp = 100 + defense * 5 + health_bonus;
    out->hp = out->max_hp;
    out->status = DOM_ACTIVE;
}

int dom_score(const DomPlayer *player)
{
    return player->wins * 1000 + player->damage * 10 + player->hp;
}

const char *dom_status_label(DomStatus status)
{
    return status == DOM_ACTIVE ? "ACTIVE" : "DOWN";
}

void dom_clone(DomPlayer *out, const DomPlayer *player)
{
    *out = *player;
}
