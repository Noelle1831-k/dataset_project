#include "common.h"

int64_t ops_checksum(const char *text) {
    uint32_t value = 2166136261u;
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        value ^= (uint32_t)(unsigned char)*cursor;
        value *= 16777619u;
    }
    return (int64_t)value;
}

int64_t ops_hit_chance(const Combatant *attacker, const Combatant *target,
                       const char *weapon, const char *distance) {
    int64_t weapon_mod = strcmp(weapon, "revolver") == 0 ? 400
        : (strcmp(weapon, "shotgun") == 0 ? 900 : 1000);
    if (strcmp(weapon, "shotgun") == 0) {
        weapon_mod += strcmp(distance, "near") == 0 ? 900
            : (strcmp(distance, "mid") == 0 ? 0 : -900);
    }
    int64_t chance_mod = strcmp(distance, "near") == 0 ? 0
        : (strcmp(distance, "mid") == 0 ? -1200 : -2400);
    int64_t chance = attacker->acc + chance_mod + weapon_mod
        - dom_defense(target->role) * 50;
    if (chance < 0) return 0;
    if (chance > 10000) return 10000;
    return chance;
}

int64_t ops_shot_damage(const Combatant *attacker, const Combatant *target,
                        const char *weapon, const char *distance) {
    int64_t base = strcmp(weapon, "revolver") == 0 ? 18
        : (strcmp(weapon, "shotgun") == 0 ? 30 : 24);
    int64_t dist = strcmp(distance, "near") == 0 ? 4
        : (strcmp(distance, "mid") == 0 ? 0 : -4);
    int64_t raw = base + dist - dom_defense(target->role)
        + (attacker->kills < 6 ? attacker->kills : 6);
    return raw < 1 ? 1 : raw;
}

StatusCode ops_register(Registry *reg, Journal *journal, const Parsed *parsed,
                        Combatant *out) {
    StatusCode status = dom_build(parsed, out);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(reg, out->ident) != NULL) {
        return ST_DUP;
    }
    status = jrn_record(journal, reg, "REGISTER");
    if (status != ST_OK) {
        return status;
    }
    return reg_add(reg, out);
}

StatusCode ops_engage(Registry *reg, Journal *journal, const Parsed *parsed,
                      EngageResult *out) {
    char attacker_id[20];
    char target_id[20];
    StatusCode status = dom_read_text(parsed, "id", attacker_id, sizeof(attacker_id));
    if (status != ST_OK) return status;
    status = dom_read_text(parsed, "target", target_id, sizeof(target_id));
    if (status != ST_OK) return status;
    Combatant *attacker = NULL;
    Combatant *target = NULL;
    status = reg_require(reg, attacker_id, &attacker);
    if (status != ST_OK) return status;
    status = reg_require(reg, target_id, &target);
    if (status != ST_OK) return status;
    if (strcmp(attacker->ident, target->ident) == 0) {
        return ST_SELF;
    }
    if (strcmp(attacker->status, "down") == 0
        || strcmp(target->status, "down") == 0) {
        return ST_DOWN;
    }
    char weapon[16];
    char distance[16];
    status = dom_read_text(parsed, "weapon", weapon, sizeof(weapon));
    if (status != ST_OK) return status;
    dom_lower(weapon, sizeof(weapon), weapon);
    if (!dom_is_weapon(weapon)) return ST_WEAPON;
    status = dom_read_text(parsed, "distance", distance, sizeof(distance));
    if (status != ST_OK) return status;
    dom_lower(distance, sizeof(distance), distance);
    if (strcmp(distance, "near") != 0 && strcmp(distance, "mid") != 0
        && strcmp(distance, "far") != 0) {
        return ST_BAD_ARG;
    }
    int64_t shots = 0;
    status = dom_read_int(parsed, "shots", 1, 6, false, 0, &shots);
    if (status != ST_OK) return status;
    if (attacker->ammo < shots) return ST_AMMO;
    status = jrn_record(journal, reg, "ENGAGE");
    if (status != ST_OK) return status;
    attacker->ammo -= shots;
    int64_t chance = ops_hit_chance(attacker, target, weapon, distance);
    int64_t hits = 0;
    int64_t damage = 0;
    for (int64_t index = 0; index < shots; ++index) {
        char material[96];
        snprintf(material, sizeof(material), "%s|%s|%" PRId64 "|%" PRId64,
                 attacker->ident, target->ident, index, attacker->ammo);
        int64_t roll = ops_checksum(material) % 10000;
        if (roll < chance) {
            int64_t dealt = ops_shot_damage(attacker, target, weapon, distance);
            target->hp -= dealt;
            if (target->hp < 0) target->hp = 0;
            ++hits;
            damage += dealt;
        }
    }
    if (target->hp == 0 && strcmp(target->status, "up") == 0) {
        strcpy(target->status, "down");
        ++attacker->kills;
        attacker->bounty += target->bounty;
    }
    strcpy(out->attacker, attacker->ident);
    strcpy(out->target, target->ident);
    out->shots = shots;
    out->hits = hits;
    out->damage = damage;
    out->target_hp = target->hp;
    strcpy(out->status, target->status);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const Parsed *parsed,
                      UpdateResult *out) {
    char ident[20];
    StatusCode status = dom_read_text(parsed, "id", ident, sizeof(ident));
    if (status != ST_OK) return status;
    Combatant *entity = reg_find(reg, ident);
    if (entity == NULL) return ST_NOT_FOUND;
    if (strcmp(entity->status, "down") == 0) return ST_DOWN;
    char field[16];
    char raw[24];
    status = dom_read_text(parsed, "field", field, sizeof(field));
    if (status != ST_OK) return status;
    status = dom_read_text(parsed, "value", raw, sizeof(raw));
    if (status != ST_OK) return status;
    dom_lower(field, sizeof(field), field);
    int field_kind = 0;
    int64_t number = 0;
    char text_value[20];
    if (strcmp(field, "hp") == 0) {
        status = lex_parse_i64(raw, 1, 200, &number);
    } else if (strcmp(field, "ammo") == 0) {
        status = lex_parse_i64(raw, 0, 50, &number);
    } else if (strcmp(field, "acc") == 0) {
        status = lex_parse_i64(raw, 0, 10000, &number);
    } else if (strcmp(field, "bounty") == 0) {
        status = lex_parse_i64(raw, 0, 1000000, &number);
    } else if (strcmp(field, "weapon") == 0) {
        field_kind = 1;
        dom_lower(text_value, sizeof(text_value), raw);
        if (!dom_is_weapon(text_value)) return ST_WEAPON;
        status = ST_OK;
    } else if (strcmp(field, "role") == 0) {
        field_kind = 2;
        dom_lower(text_value, sizeof(text_value), raw);
        if (!dom_is_role(text_value)) return ST_ROLE;
        status = ST_OK;
    } else {
        return ST_BAD_ARG;
    }
    if (status != ST_OK) return status;
    if (field_kind == 0) {
        snprintf(text_value, sizeof(text_value), "%" PRId64, number);
    }
    status = jrn_record(journal, reg, "UPDATE");
    if (status != ST_OK) return status;
    if (field_kind == 0) {
        if (strcmp(field, "hp") == 0) entity->hp = number;
        if (strcmp(field, "ammo") == 0) entity->ammo = number;
        if (strcmp(field, "acc") == 0) entity->acc = number;
        if (strcmp(field, "bounty") == 0) entity->bounty = number;
    } else if (field_kind == 1) {
        strcpy(entity->weapon, text_value);
    } else {
        strcpy(entity->role, text_value);
    }
    strcpy(out->ident, entity->ident);
    strcpy(out->field, field);
    strcpy(out->value, text_value);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const Parsed *parsed,
                      char *out_ident, size_t cap) {
    char ident[20];
    StatusCode status = dom_read_text(parsed, "id", ident, sizeof(ident));
    if (status != ST_OK) return status;
    Combatant *entity = reg_find(reg, ident);
    if (entity == NULL) return ST_NOT_FOUND;
    status = jrn_record(journal, reg, "REMOVE");
    if (status != ST_OK) return status;
    Combatant removed;
    status = reg_remove(reg, ident, &removed);
    if (status != ST_OK) return status;
    if (strlen(removed.ident) >= cap) return ST_BAD_ARG;
    strcpy(out_ident, removed.ident);
    return ST_OK;
}
