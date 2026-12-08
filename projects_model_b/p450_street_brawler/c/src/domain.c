#include "common.h"

static const char *STATUS_NAMES[] = {"active", "ko"};
static const char *GUARD_NAMES[] = {"none", "hold", "dodge"};

Fighter dom_create_fighter(const char *id, int64_t hp, int64_t max_hp,
                           int64_t attack) {
  Fighter fighter;
  memset(&fighter, 0, sizeof(fighter));
  snprintf(fighter.id, sizeof(fighter.id), "%s", id);
  fighter.hp = hp;
  fighter.max_hp = max_hp;
  fighter.attack = attack;
  fighter.status = 0;
  fighter.guard = 0;
  return fighter;
}

int dom_valid_guard(const char *mode) {
  return strcmp(mode, "none") == 0 || strcmp(mode, "hold") == 0 ||
         strcmp(mode, "dodge") == 0;
}

int dom_stance_divisor(Fighter *target) {
  int divisor = 1;
  if (target->guard == 1) divisor = 2;
  else if (target->guard == 2) divisor = 4;
  target->guard = 0;
  return divisor;
}

void dom_apply_damage(Fighter *attacker, Fighter *target, int64_t damage) {
  target->hp -= damage;
  if (target->hp < 0) target->hp = 0;
  attacker->score += damage;
  if (target->hp == 0) {
    target->status = 1;
    target->guard = 0;
    attacker->kos += 1;
    attacker->score += 50;
  }
}

void dom_fighter_line(const Fighter *fighter, char *out, size_t cap) {
  snprintf(out, cap,
           "FIGHTER id=%s hp=%" PRId64 " maxhp=%" PRId64 " atk=%" PRId64
           " status=%s guard=%s meter=%" PRId64 " score=%" PRId64
           " kos=%" PRId64,
           fighter->id, fighter->hp, fighter->max_hp, fighter->attack,
           dom_status_name(fighter->status), dom_guard_name(fighter->guard),
           fighter->meter, fighter->score, fighter->kos);
}

const char *dom_status_name(int status) {
  return STATUS_NAMES[status == 0 ? 0 : 1];
}

const char *dom_guard_name(int guard) {
  if (guard < 0 || guard > 2) return "none";
  return GUARD_NAMES[guard];
}
