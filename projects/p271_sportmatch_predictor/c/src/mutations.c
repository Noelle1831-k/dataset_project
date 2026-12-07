#include "app.h"

void cmd_team(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    if (!arg_count(ntokens, 7)) {
        append_line(out, cap, "ERR ARG_COUNT");
        return;
    }
    if (!is_id(tokens[1]) || !is_id(tokens[2])) {
        append_line(out, cap, "ERR BAD_ID");
        return;
    }
    long long nums[5];
    for (int i = 0; i < 5; i += 1) {
        if (!parse_nonneg(tokens[3 + i], &nums[i])) {
            append_line(out, cap, "ERR BAD_INT");
            return;
        }
    }
    int idx = find_team(store, tokens[1]);
    Team fresh = make_team(tokens[2], nums[0], nums[1], nums[2], nums[3], nums[4]);
    snprintf(fresh.tid, ID_LEN, "%s", tokens[1]);
    if (idx >= 0) {
        Team previous = store->teams[idx];
        store->teams[idx] = fresh;
        record_action(hist, KIND_TEAM_UPDATE, tokens[1], &previous);
        append_line(out, cap, "OK TEAM %s UPDATE", tokens[1]);
        return;
    }
    if (store->team_count >= MAX_TEAMS) {
        append_line(out, cap, "ERR CAPACITY");
        return;
    }
    store->teams[store->team_count] = fresh;
    store->team_count += 1;
    record_action(hist, KIND_TEAM_NEW, tokens[1], NULL);
    append_line(out, cap, "OK TEAM %s NEW", tokens[1]);
}

void cmd_fixture(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    if (!arg_count(ntokens, 3)) {
        append_line(out, cap, "ERR ARG_COUNT");
        return;
    }
    if (!is_id(tokens[1]) || !is_id(tokens[2]) || !is_id(tokens[3])) {
        append_line(out, cap, "ERR BAD_ID");
        return;
    }
    if (fixture_exists(store, tokens[1])) {
        append_line(out, cap, "ERR DUP_FIXTURE");
        return;
    }
    int home = find_team(store, tokens[2]);
    int away = find_team(store, tokens[3]);
    if (home < 0 || away < 0) {
        append_line(out, cap, "ERR NO_TEAM");
        return;
    }
    if (strcmp(tokens[2], tokens[3]) == 0) {
        append_line(out, cap, "ERR SAME_TEAM");
        return;
    }
    if (strcmp(store->teams[home].sport, store->teams[away].sport) != 0) {
        append_line(out, cap, "ERR SPORT_MISMATCH");
        return;
    }
    if (store->fixture_count >= MAX_FIXTURES) {
        append_line(out, cap, "ERR CAPACITY");
        return;
    }
    store->seq += 1;
    Fixture fixture = make_fixture(tokens[1], tokens[2], tokens[3], store->teams[home].sport, store->seq);
    store->fixtures[store->fixture_count] = fixture;
    store->fixture_count += 1;
    record_action(hist, KIND_FIXTURE, tokens[1], NULL);
    append_line(out, cap, "OK FIXTURE %s", tokens[1]);
}

void cmd_predict(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    if (!arg_count(ntokens, 1)) {
        append_line(out, cap, "ERR ARG_COUNT");
        return;
    }
    if (!is_id(tokens[1])) {
        append_line(out, cap, "ERR BAD_ID");
        return;
    }
    int idx = find_fixture(store, tokens[1]);
    if (idx < 0) {
        append_line(out, cap, "ERR NO_FIXTURE");
        return;
    }
    Fixture *fixture = &store->fixtures[idx];
    if (fixture->has_pred) {
        append_line(out, cap, "ERR DUP_PREDICT");
        return;
    }
    long long p_home = 0;
    long long p_draw = 0;
    long long p_away = 0;
    distribution(store, tokens[1], &p_home, &p_draw, &p_away);
    const char *pick = pick_outcome(p_home, p_draw, p_away);
    fixture->has_pred = true;
    fixture->ph = p_home;
    fixture->pd = p_draw;
    fixture->pa = p_away;
    snprintf(fixture->pick, sizeof(fixture->pick), "%s", pick);
    record_action(hist, KIND_PREDICT, tokens[1], NULL);
    long long conf = max3(p_home, p_draw, p_away);
    append_line(out, cap, "PREDICT %s %lld %lld %lld %s %lld", tokens[1], p_home, p_draw, p_away, pick, conf);
}

void cmd_eval(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    if (!arg_count(ntokens, 3)) {
        append_line(out, cap, "ERR ARG_COUNT");
        return;
    }
    if (!is_id(tokens[1])) {
        append_line(out, cap, "ERR BAD_ID");
        return;
    }
    long long home_score = 0;
    long long away_score = 0;
    if (!parse_nonneg(tokens[2], &home_score) || !parse_nonneg(tokens[3], &away_score)) {
        append_line(out, cap, "ERR BAD_INT");
        return;
    }
    int idx = find_fixture(store, tokens[1]);
    if (idx < 0) {
        append_line(out, cap, "ERR NO_FIXTURE");
        return;
    }
    Fixture *fixture = &store->fixtures[idx];
    if (!fixture->has_pred) {
        append_line(out, cap, "ERR NO_PREDICT");
        return;
    }
    if (fixture->evaluated) {
        append_line(out, cap, "ERR DUP_EVAL");
        return;
    }
    const char *actual = "AWAY";
    if (home_score > away_score) {
        actual = "HOME";
    } else if (home_score == away_score) {
        actual = "DRAW";
    }
    long long skill = skill_score(fixture->ph, fixture->pd, fixture->pa, actual);
    fixture->evaluated = true;
    snprintf(fixture->actual, sizeof(fixture->actual), "%s", actual);
    fixture->skill = skill;
    record_action(hist, KIND_EVAL, tokens[1], NULL);
    long long correct = strcmp(fixture->pick, actual) == 0 ? 1 : 0;
    append_line(out, cap, "EVAL %s %s %lld %lld", tokens[1], actual, correct, skill);
}
