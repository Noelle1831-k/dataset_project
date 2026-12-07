#include "app.h"

void apply_command(Store *store, History *history, const Command *command, char *output) {
    if (strcmp(command->name, "DEF") == 0) {
        if (store_find_asset(store, command->words[0]) != NULL) {
            snprintf(output, LINE_BUFFER, "ERR DUP");
            return;
        }
        Asset asset;
        snprintf(asset.id, ID_BUFFER, "%s", command->words[0]);
        snprintf(asset.kind, KIND_BUFFER, "%s", command->words[1]);
        snprintf(asset.color, COLOR_BUFFER, "%s", command->words[2]);
        asset.w = command->nums[0];
        asset.h = command->nums[1];
        history_remember(history, store);
        int base = store_add_asset(store, &asset);
        snprintf(output, LINE_BUFFER, "OK DEF %s %d", asset.id, base);
        return;
    }
    if (strcmp(command->name, "ADD") == 0) {
        if (store_find_deco(store, command->words[0]) >= 0) {
            snprintf(output, LINE_BUFFER, "ERR DUP");
            return;
        }
        if (store_find_asset(store, command->words[1]) == NULL) {
            snprintf(output, LINE_BUFFER, "ERR MISSING");
            return;
        }
        Deco deco;
        snprintf(deco.id, ID_BUFFER, "%s", command->words[0]);
        snprintf(deco.asset, ID_BUFFER, "%s", command->words[1]);
        deco.x = command->nums[0];
        deco.y = command->nums[1];
        deco.scale = command->nums[2];
        history_remember(history, store);
        int area = store_add_deco(store, &deco);
        snprintf(output, LINE_BUFFER, "OK ADD %s %d", deco.id, area);
        return;
    }
    if (strcmp(command->name, "MOVE") == 0) {
        int index = store_find_deco(store, command->words[0]);
        if (index < 0) {
            snprintf(output, LINE_BUFFER, "ERR MISSING");
            return;
        }
        history_remember(history, store);
        store_move_deco(store, index, command->nums[0], command->nums[1]);
        snprintf(output, LINE_BUFFER, "OK MOVE %s %d %d", command->words[0], command->nums[0], command->nums[1]);
        return;
    }
    if (strcmp(command->name, "SCALE") == 0) {
        int index = store_find_deco(store, command->words[0]);
        if (index < 0) {
            snprintf(output, LINE_BUFFER, "ERR MISSING");
            return;
        }
        history_remember(history, store);
        int area = store_scale_deco(store, index, command->nums[0]);
        snprintf(output, LINE_BUFFER, "OK SCALE %s %d %d", command->words[0], command->nums[0], area);
        return;
    }
    if (strcmp(command->name, "DEL") == 0) {
        int index = store_find_deco(store, command->words[0]);
        if (index < 0) {
            snprintf(output, LINE_BUFFER, "ERR MISSING");
            return;
        }
        history_remember(history, store);
        store_delete_deco(store, index);
        snprintf(output, LINE_BUFFER, "OK DEL %s", command->words[0]);
        return;
    }
    if (strcmp(command->name, "UNDO") == 0) {
        int count = command->nums[0];
        if (history_depth(history) < count || !history_undo(history, store, count)) {
            snprintf(output, LINE_BUFFER, "ERR UNDO");
            return;
        }
        snprintf(output, LINE_BUFFER, "OK UNDO %d", count);
        return;
    }
    snprintf(output, LINE_BUFFER, "ERR CMD");
}
