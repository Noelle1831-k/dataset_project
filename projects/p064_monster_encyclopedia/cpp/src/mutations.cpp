#include "app.hpp"

MutationResult make_ok(const std::string &text) {
    MutationResult result;
    result.ok = true;
    result.has_entry = false;
    result.text = text;
    result.entry.op = "";
    result.entry.mid = 0;
    result.entry.reward = 0;
    return result;
}

MutationResult make_err(const std::string &code) {
    MutationResult result = make_ok(code);
    result.ok = false;
    return result;
}

static bool validate_value(const std::string &field, const std::string &raw,
                           int &numeric, std::string &code) {
    if (field == "name" || field == "family" || field == "weakness") {
        int limit = field_word_limit(field);
        if (!is_word(raw, limit)) {
            code = "ARG";
            return false;
        }
        return true;
    }
    if (!parse_uint(raw, numeric)) {
        code = "ARG";
        return false;
    }
    int low = 0;
    int high = 0;
    field_bounds(field, low, high);
    if (numeric < low || numeric > high) {
        code = "DOMAIN";
        return false;
    }
    return true;
}

void apply_update(Monster &mon, const std::string &field, int numeric,
                  const std::string &text) {
    if (field == "name") {
        mon.name = text;
    } else if (field == "family") {
        mon.family = text;
    } else if (field == "tier") {
        mon.tier = numeric;
    } else if (field == "hp") {
        mon.hp = numeric;
    } else if (field == "atk") {
        mon.atk = numeric;
    } else if (field == "def") {
        mon.dfn = numeric;
    } else if (field == "reward") {
        mon.reward = numeric;
    } else {
        mon.weakness = text;
    }
}

std::string read_field(const Monster &mon, const std::string &field) {
    if (field == "name") {
        return mon.name;
    }
    if (field == "family") {
        return mon.family;
    }
    if (field == "tier") {
        return std::to_string(mon.tier);
    }
    if (field == "hp") {
        return std::to_string(mon.hp);
    }
    if (field == "atk") {
        return std::to_string(mon.atk);
    }
    if (field == "def") {
        return std::to_string(mon.dfn);
    }
    if (field == "reward") {
        return std::to_string(mon.reward);
    }
    return mon.weakness;
}

MutationResult add_monster(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 9) {
        return make_err("ARG");
    }
    int mid = 0;
    if (!parse_uint(args[0], mid)) {
        return make_err("ARG");
    }
    if (mid < 1 || mid > 9999) {
        return make_err("DOMAIN");
    }
    if (!is_word(args[1], MON_NAME_MAX)) {
        return make_err("ARG");
    }
    if (!is_word(args[2], FAMILY_MAX)) {
        return make_err("ARG");
    }
    int low_bounds[5] = {1, 1, 0, 0, 0};
    int high_bounds[5] = {10, 99999, 9999, 9999, 9999};
    int numbers[5];
    for (int slot = 0; slot < 5; slot += 1) {
        int value = 0;
        if (!parse_uint(args[static_cast<size_t>(3 + slot)], value)) {
            return make_err("ARG");
        }
        if (value < low_bounds[slot] || value > high_bounds[slot]) {
            return make_err("DOMAIN");
        }
        numbers[slot] = value;
    }
    if (!is_word(args[8], WEAK_MAX)) {
        return make_err("ARG");
    }
    if (store_find(state, mid) != NULL) {
        return make_err("DUP");
    }
    if (store_full(state)) {
        return make_err("FULL");
    }
    Monster mon;
    mon.mid = mid;
    mon.name = args[1];
    mon.family = args[2];
    mon.tier = numbers[0];
    mon.hp = numbers[1];
    mon.atk = numbers[2];
    mon.dfn = numbers[3];
    mon.reward = numbers[4];
    mon.weakness = args[8];
    mon.defeated = false;
    store_insert(state, mon);
    state.version += 1;
    std::string payload = "ADD " + std::to_string(mid) + " " + std::to_string(threat_score(mon));
    return make_ok(payload);
}

MutationResult update_monster(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return make_err("ARG");
    }
    int mid = 0;
    if (!parse_uint(args[0], mid)) {
        return make_err("ARG");
    }
    if (mid < 1 || mid > 9999) {
        return make_err("DOMAIN");
    }
    const std::string &field = args[1];
    if (!is_field(field)) {
        return make_err("FIELD");
    }
    Monster *mon = store_find(state, mid);
    if (mon == NULL) {
        return make_err("NOENT");
    }
    int numeric = 0;
    std::string code = "";
    if (!validate_value(field, args[2], numeric, code)) {
        return make_err(code);
    }
    MutationResult result = make_ok("UPDATE " + std::to_string(mid) + " " + field + " " + args[2]);
    result.has_entry = true;
    result.entry.op = "UPDATE";
    result.entry.mid = mid;
    result.entry.field = field;
    result.entry.old_value = read_field(*mon, field);
    result.entry.reward = 0;
    apply_update(*mon, field, numeric, args[2]);
    state.version += 1;
    return result;
}

MutationResult defeat_monster(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return make_err("ARG");
    }
    int mid = 0;
    if (!parse_uint(args[0], mid)) {
        return make_err("ARG");
    }
    if (mid < 1 || mid > 9999) {
        return make_err("DOMAIN");
    }
    Monster *mon = store_find(state, mid);
    if (mon == NULL) {
        return make_err("NOENT");
    }
    if (mon->defeated) {
        return make_err("ALREADY");
    }
    mon->defeated = true;
    state.defeats += 1;
    state.total_reward += mon->reward;
    state.version += 1;
    MutationResult result = make_ok("DEFEAT " + std::to_string(mid) + " " +
                                    std::to_string(mon->reward) + " " +
                                    std::to_string(state.total_reward));
    result.has_entry = true;
    result.entry.op = "DEFEAT";
    result.entry.mid = mid;
    result.entry.reward = mon->reward;
    return result;
}
