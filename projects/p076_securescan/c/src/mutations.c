#include "app.h"

void mutation_add(Store *store, History *history, int argc, char **argv, FILE *out) {
    long long asset_id = 0;
    long long risk = 0;
    long long baseline = 0;
    if (argc != 5) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!parse_int(argv[0], MIN_ID, MAX_ID, &asset_id) ||
        !parse_int(argv[3], 0, MAX_RISK, &risk) ||
        !parse_int(argv[4], 0, MAX_HASH, &baseline)) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!valid_name(argv[1]) || !valid_kind(argv[2])) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (store_find(store, (int)asset_id) != NULL) {
        fprintf(out, "ERR EXISTS\n");
        return;
    }
    history_push(history, store, "ADD", (int)asset_id);
    Asset asset = asset_create((int)asset_id, argv[1], argv[2], risk, baseline);
    store_add(store, &asset);
    fprintf(out, "OK ADD %lld %lld %lld\n", asset_id, risk, baseline);
}

void mutation_scan(Store *store, History *history, int argc, char **argv, FILE *out) {
    long long asset_id = 0;
    long long severity = 0;
    if (argc != 3) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!parse_int(argv[0], MIN_ID, MAX_ID, &asset_id) ||
        !parse_int(argv[2], 1, 5, &severity)) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!valid_code(argv[1])) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (store_find(store, (int)asset_id) == NULL) {
        fprintf(out, "ERR NOT_FOUND\n");
        return;
    }
    history_push(history, store, "SCAN", (int)asset_id);
    Asset *asset = store_find(store, (int)asset_id);
    long long points = severity * 10;
    asset->findings += 1;
    asset->threat_points += points;
    if (severity > asset->max_severity) {
        asset->max_severity = severity;
    }
    if (severity >= 4) {
        store_add_alert(store, (int)asset_id, "THREAT", severity, argv[1]);
    }
    fprintf(out, "OK SCAN %lld %lld %lld\n", asset_id, points, asset->findings);
}

void mutation_verify(Store *store, History *history, int argc, char **argv, FILE *out) {
    long long asset_id = 0;
    long long supplied_hash = 0;
    if (argc != 2) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!parse_int(argv[0], MIN_ID, MAX_ID, &asset_id) ||
        !parse_int(argv[1], 0, MAX_HASH, &supplied_hash)) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (store_find(store, (int)asset_id) == NULL) {
        fprintf(out, "ERR NOT_FOUND\n");
        return;
    }
    history_push(history, store, "VERIFY", (int)asset_id);
    Asset *asset = store_find(store, (int)asset_id);
    asset->verify_count += 1;
    asset->last_hash = supplied_hash;
    const char *status = "SAME";
    if (supplied_hash == asset->baseline_hash) {
        asset->tampered = 0;
    } else {
        asset->tampered = 1;
        asset->drift += 1;
        store_add_alert(store, (int)asset_id, "INTEGRITY", 3, "HASH_CHANGED");
        status = "CHANGED";
    }
    fprintf(out, "OK VERIFY %lld %s %lld\n", asset_id, status, asset->drift);
}

void mutation_update(Store *store, History *history, int argc, char **argv, FILE *out) {
    long long asset_id = 0;
    long long new_risk = 0;
    if (argc != 2) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!parse_int(argv[0], MIN_ID, MAX_ID, &asset_id) ||
        !parse_int(argv[1], 0, MAX_RISK, &new_risk)) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    Asset *asset = store_find(store, (int)asset_id);
    if (asset == NULL) {
        fprintf(out, "ERR NOT_FOUND\n");
        return;
    }
    long long old_risk = asset->risk;
    history_push(history, store, "UPDATE", (int)asset_id);
    asset->risk = new_risk;
    fprintf(out, "OK UPDATE %lld %lld %lld\n", asset_id, old_risk, new_risk);
}

void mutation_delete(Store *store, History *history, int argc, char **argv, FILE *out) {
    long long asset_id = 0;
    if (argc != 1) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!parse_int(argv[0], MIN_ID, MAX_ID, &asset_id)) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (store_find(store, (int)asset_id) == NULL) {
        fprintf(out, "ERR NOT_FOUND\n");
        return;
    }
    history_push(history, store, "DELETE", (int)asset_id);
    store_remove(store, (int)asset_id);
    fprintf(out, "OK DELETE %lld\n", asset_id);
}
