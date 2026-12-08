#include "common.h"

StatusCode ops_engine_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    engine->journal.count = 0;
    engine->turn = 0;
    return ST_OK;
}

void ops_engine_dispose(OperationEngine *engine) {
    jrn_clear(&engine->journal);
}

StatusCode ops_init(OperationEngine *engine, const ParsedLine *line) {
    if (lex_allow_only(line, NULL, 0) != ST_OK) {
        return ST_BAD_ARG;
    }
    reg_clear(&engine->registry);
    jrn_clear(&engine->journal);
    engine->turn = 0;
    printf("OK INIT turn=0 territories=0\n");
    return ST_OK;
}

StatusCode ops_register(OperationEngine *engine, const ParsedLine *line) {
    Territory territory;
    StatusCode status = dom_build_territory(line, &territory);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(&engine->registry, territory.id) >= 0) {
        return ST_DUPLICATE;
    }
    status = jrn_capture(&engine->journal, &engine->registry, engine->turn);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(&engine->registry, &territory);
    if (status != ST_OK) {
        return status;
    }
    printf("OK REGISTER id=%s owner=%s terrain=%s turn=%" PRId64
           " total=%d\n", territory.id, territory.owner,
           dom_terrain_name(territory.terrain), engine->turn,
           reg_count(&engine->registry));
    return ST_OK;
}

static bool has_mode(const ParsedLine *line, const char **mode) {
    int index = lex_find_arg(line, "mode");
    if (index < 0) {
        return false;
    }
    *mode = line->args[index].value;
    return true;
}

StatusCode ops_mobilize(OperationEngine *engine, const ParsedLine *line) {
    static const char *const allowed[] = {"id", "mode", "troops"};
    static const char *const mode_allowed[] = {"id", "mode"};
    char id[ID_CAP];
    const char *mode = NULL;
    Territory *territory;
    StatusCode status = lex_allow_only(line, allowed, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_text_arg(line, "id", id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    if (!has_mode(line, &mode)) {
        return ST_BAD_ARG;
    }
    territory = reg_require(&engine->registry, id);
    if (territory == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(mode, "train") == 0) {
        int64_t amount;
        int64_t cost;
        status = lex_required_int(line, "troops", 1, 100000, &amount);
        if (status != ST_OK) {
            return status;
        }
        cost = amount * dom_train_cost(territory->terrain);
        if (territory->gold < cost) {
            return ST_BAD_ARG;
        }
        if (territory->troops + amount > MAX_TROOPS) {
            return ST_BAD_RANGE;
        }
        status = jrn_capture(&engine->journal, &engine->registry, engine->turn);
        if (status != ST_OK) {
            return status;
        }
        territory->gold -= cost;
        territory->troops += amount;
        printf("OK MOBILIZE id=%s mode=train troops=%" PRId64
               " gold=%" PRId64 " cost=%" PRId64 " turn=%" PRId64 "\n",
               id, territory->troops, territory->gold, cost, engine->turn);
        return ST_OK;
    }
    if (strcmp(mode, "fortify") == 0) {
        int64_t cost;
        status = lex_allow_only(line, mode_allowed, 2);
        if (status != ST_OK) {
            return status;
        }
        if (territory->fort >= 5) {
            return ST_BAD_ARG;
        }
        cost = (territory->fort + 1) * 400;
        if (territory->gold < cost) {
            return ST_BAD_ARG;
        }
        status = jrn_capture(&engine->journal, &engine->registry, engine->turn);
        if (status != ST_OK) {
            return status;
        }
        territory->fort += 1;
        territory->gold -= cost;
        printf("OK MOBILIZE id=%s mode=fortify fort=%" PRId64
               " gold=%" PRId64 " cost=%" PRId64 " turn=%" PRId64 "\n",
               id, territory->fort, territory->gold, cost, engine->turn);
        return ST_OK;
    }
    if (strcmp(mode, "develop") == 0) {
        int64_t cost;
        status = lex_allow_only(line, mode_allowed, 2);
        if (status != ST_OK) {
            return status;
        }
        if (territory->develop >= 5) {
            return ST_BAD_ARG;
        }
        cost = (territory->develop + 1) * 600;
        if (territory->gold < cost) {
            return ST_BAD_ARG;
        }
        status = jrn_capture(&engine->journal, &engine->registry, engine->turn);
        if (status != ST_OK) {
            return status;
        }
        territory->develop += 1;
        territory->income += 150;
        territory->gold -= cost;
        printf("OK MOBILIZE id=%s mode=develop develop=%" PRId64
               " income=%" PRId64 " gold=%" PRId64 " cost=%" PRId64
               " turn=%" PRId64 "\n", id, territory->develop,
               territory->income, territory->gold, cost, engine->turn);
        return ST_OK;
    }
    return ST_BAD_ARG;
}

static void apply_income(Registry *registry) {
    for (int index = 0; index < registry->count; ++index) {
        Territory *territory = &registry->items[index];
        int64_t next = territory->gold + territory->income;
        territory->gold = next > MAX_GOLD ? MAX_GOLD : next;
    }
}

StatusCode ops_march(OperationEngine *engine, const ParsedLine *line) {
    static const char *const allowed[] = {"from", "to", "troops"};
    char source_id[ID_CAP];
    char target_id[ID_CAP];
    int64_t committed;
    Territory *source;
    Territory *target;
    int64_t attack_power;
    int64_t defend_power;
    StatusCode status = lex_allow_only(line, allowed, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_text_arg(line, "from", source_id, sizeof(source_id));
    if (status != ST_OK) {
        return status;
    }
    status = lex_text_arg(line, "to", target_id, sizeof(target_id));
    if (status != ST_OK) {
        return status;
    }
    status = lex_required_int(line, "troops", 1, MAX_TROOPS, &committed);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(source_id, target_id) == 0) {
        return ST_BAD_ARG;
    }
    source = reg_require(&engine->registry, source_id);
    target = reg_require(&engine->registry, target_id);
    if (source == NULL || target == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(source->owner, target->owner) == 0) {
        return ST_BAD_ARG;
    }
    if (committed > source->troops) {
        return ST_BAD_RANGE;
    }
    status = jrn_capture(&engine->journal, &engine->registry, engine->turn);
    if (status != ST_OK) {
        return status;
    }
    attack_power = committed * 100;
    defend_power = dom_combat_defense(target) * dom_defense_bp(target->terrain)
        / 10000;
    source->troops -= committed;
    if (attack_power > defend_power) {
        int64_t losses = defend_power * committed
            / (attack_power + defend_power);
        int64_t survivors = committed - losses;
        target->owner[0] = '\0';
        strcpy(target->owner, source->owner);
        target->troops = survivors;
        target->defense /= 2;
        target->fort = target->fort > 0 ? target->fort - 1 : 0;
        printf("OK MARCH result=WIN from=%s to=%s committed=%" PRId64
               " survivors=%" PRId64 " captured=1 turn=%" PRId64 "\n",
               source_id, target_id, committed, survivors, engine->turn + 1);
    } else {
        int64_t defender_loss = attack_power * target->troops
            / (defend_power + attack_power);
        target->troops = target->troops > defender_loss
            ? target->troops - defender_loss : 0;
        target->defense = target->defense > defender_loss / 4
            ? target->defense - defender_loss / 4 : 0;
        printf("OK MARCH result=REPEL from=%s to=%s committed=%" PRId64
               " defender_loss=%" PRId64 " captured=0 turn=%" PRId64 "\n",
               source_id, target_id, committed, defender_loss,
               engine->turn + 1);
    }
    engine->turn += 1;
    apply_income(&engine->registry);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *line) {
    static const char *const allowed[] = {"n"};
    int64_t n_value;
    JournalFrame frame;
    StatusCode status = lex_allow_only(line, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_optional_int(line, "n", 1, 1, 1000, &n_value);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_undo(&engine->journal, (int)n_value, &frame);
    if (status != ST_OK) {
        return status;
    }
    reg_restore(&engine->registry, frame.items, frame.count);
    engine->turn = frame.turn;
    jrn_free_frame(&frame);
    printf("OK ROLLBACK turn=%" PRId64 " territories=%d\n",
           engine->turn, reg_count(&engine->registry));
    return ST_OK;
}

StatusCode ops_inspect(OperationEngine *engine, const ParsedLine *line,
                       const Territory **out) {
    static const char *const allowed[] = {"id"};
    char id[ID_CAP];
    StatusCode status = lex_allow_only(line, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_text_arg(line, "id", id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    *out = reg_require_const(&engine->registry, id);
    if (*out == NULL) {
        return ST_NOT_FOUND;
    }
    return ST_OK;
}
