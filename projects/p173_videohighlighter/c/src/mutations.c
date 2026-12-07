#include "app.h"

void cmd_config(Store *store, History *hist, char **tokens, int ntok, Out *out) {
    Parsed target;
    Parsed maxc;
    Parsed mins;
    if (ntok != 4) {
        out_add(out, "ERR ARGS");
        return;
    }
    target = classify_int(tokens[1], 1, MAX_MS);
    if (target.code != PARSE_OK) {
        out_addf(out, "ERR %s", parse_code_label(target.code));
        return;
    }
    maxc = classify_int(tokens[2], 1, MAX_CLIPS_LIMIT);
    if (maxc.code != PARSE_OK) {
        out_addf(out, "ERR %s", parse_code_label(maxc.code));
        return;
    }
    mins = classify_int(tokens[3], 0, MAX_SCORE);
    if (mins.code != PARSE_OK) {
        out_addf(out, "ERR %s", parse_code_label(mins.code));
        return;
    }
    history_push(store, hist);
    store_set_config(store, (int)target.value, (int)maxc.value, (int)mins.value);
    out_addf(out, "OK CONFIG %d %d %d", (int)target.value, (int)maxc.value, (int)mins.value);
}

void cmd_add(Store *store, History *hist, char **tokens, int ntok, Out *out) {
    Parsed start;
    Parsed end;
    Parsed score;
    if (ntok != 5) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!valid_id(tokens[1])) {
        out_add(out, "ERR ID");
        return;
    }
    start = classify_int(tokens[2], 0, MAX_MS);
    if (start.code != PARSE_OK) {
        out_addf(out, "ERR %s", parse_code_label(start.code));
        return;
    }
    end = classify_int(tokens[3], 1, MAX_MS);
    if (end.code != PARSE_OK) {
        out_addf(out, "ERR %s", parse_code_label(end.code));
        return;
    }
    if (end.value <= start.value) {
        out_add(out, "ERR RANGE");
        return;
    }
    score = classify_int(tokens[4], 0, MAX_SCORE);
    if (score.code != PARSE_OK) {
        out_addf(out, "ERR %s", parse_code_label(score.code));
        return;
    }
    if (store_has(store, tokens[1])) {
        out_add(out, "ERR DUPLICATE");
        return;
    }
    if (store_count(store) >= STORE_CAPACITY) {
        out_add(out, "ERR CAP");
        return;
    }
    history_push(store, hist);
    store_put(store, tokens[1], (int)start.value, (int)end.value, (int)score.value);
    out_addf(out, "OK ADD %s %d", tokens[1], store_count(store));
}

void cmd_update(Store *store, History *hist, char **tokens, int ntok, Out *out) {
    Parsed score;
    Clip *clip;
    if (ntok != 3) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!valid_id(tokens[1])) {
        out_add(out, "ERR ID");
        return;
    }
    score = classify_int(tokens[2], 0, MAX_SCORE);
    if (score.code != PARSE_OK) {
        out_addf(out, "ERR %s", parse_code_label(score.code));
        return;
    }
    clip = store_find(store, tokens[1]);
    if (clip == NULL) {
        out_add(out, "ERR NOTFOUND");
        return;
    }
    history_push(store, hist);
    clip->score = (int)score.value;
    out_addf(out, "OK UPDATE %s %d %d", tokens[1], (int)score.value, store_count(store));
}

void cmd_del(Store *store, History *hist, char **tokens, int ntok, Out *out) {
    if (ntok != 2) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!valid_id(tokens[1])) {
        out_add(out, "ERR ID");
        return;
    }
    if (!store_has(store, tokens[1])) {
        out_add(out, "ERR NOTFOUND");
        return;
    }
    history_push(store, hist);
    store_drop(store, tokens[1]);
    out_addf(out, "OK DEL %s %d", tokens[1], store_count(store));
}
