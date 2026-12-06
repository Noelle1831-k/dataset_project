#include "app.hpp"

std::string do_add(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return "ERR ARGS";
    }
    const std::string &sid = tokens[1];
    const std::string &name = tokens[2];
    const std::string &category = tokens[3];
    if (!is_ident(sid, MAX_ID_LEN)) {
        return "ERR ARGS";
    }
    if (!is_ident(name, MAX_NAME_LEN)) {
        return "ERR ARGS";
    }
    if (!is_ident(category, MAX_CATEGORY_LEN)) {
        return "ERR ARGS";
    }
    long long difficulty = 0;
    long long target = 0;
    if (!parse_int(tokens[4], difficulty) || !parse_int(tokens[5], target)) {
        return "ERR ARGS";
    }
    if (difficulty < 1 || difficulty > 10) {
        return "ERR RANGE";
    }
    if (target < 1 || target > 1000000) {
        return "ERR RANGE";
    }
    if (store.get(sid) != NULL) {
        return "ERR DUP_ID";
    }
    if (store.count() >= MAX_SKILLS) {
        return "ERR FULL";
    }
    Skill skill(sid, name, category, (int)difficulty, (int)target);
    store.add(skill);
    history_record(store, false, skill.clone());
    return "OK ADD " + sid;
}

std::string do_log(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARGS";
    }
    long long reps = 0;
    long long points = 0;
    if (!parse_int(tokens[2], reps) || !parse_int(tokens[3], points)) {
        return "ERR ARGS";
    }
    if (reps < 1 || reps > 1000 || points < 0 || points > 1000) {
        return "ERR RANGE";
    }
    Skill *skill = store.get(tokens[1]);
    if (skill == NULL) {
        return "ERR NO_ID";
    }
    history_record(store, true, skill->clone());
    skill->total_reps += reps;
    skill->total_points += points;
    if (points > skill->best) {
        skill->best = points;
    }
    skill->log_count += 1;
    return "OK LOG " + skill->sid + " " + std::to_string(progress_of(*skill));
}

std::string do_set(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARGS";
    }
    Skill *skill = store.get(tokens[1]);
    if (skill == NULL) {
        return "ERR NO_ID";
    }
    const std::string &field = tokens[2];
    const std::string &raw = tokens[3];
    if (field == "difficulty") {
        long long value = 0;
        if (!parse_int(raw, value)) {
            return "ERR ARGS";
        }
        if (value < 1 || value > 10) {
            return "ERR RANGE";
        }
        history_record(store, true, skill->clone());
        skill->difficulty = (int)value;
    } else if (field == "target") {
        long long value = 0;
        if (!parse_int(raw, value)) {
            return "ERR ARGS";
        }
        if (value < 1 || value > 1000000) {
            return "ERR RANGE";
        }
        history_record(store, true, skill->clone());
        skill->target = (int)value;
    } else if (field == "status") {
        int idx = status_index(raw);
        if (idx < 0) {
            return "ERR STATUS";
        }
        history_record(store, true, skill->clone());
        skill->status = idx;
    } else {
        return "ERR FIELD";
    }
    return "OK SET " + skill->sid + " " + field + " " + raw;
}

std::string do_del(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    const std::string &sid = tokens[1];
    if (!is_ident(sid, MAX_ID_LEN)) {
        return "ERR ARGS";
    }
    int idx = store.find_index(sid);
    if (idx < 0) {
        return "ERR NO_ID";
    }
    history_record(store, true, store.skills[(std::size_t)idx].clone());
    store.remove_at(idx);
    return "OK DEL " + sid;
}
