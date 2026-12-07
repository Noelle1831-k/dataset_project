#include "app.hpp"

std::string apply_command(Store &store, History &history, const Command &command) {
    if (command.name == "DEF") {
        const std::string &id = command.words[0];
        if (store.assets.find(id) != store.assets.end()) {
            return "ERR DUP";
        }
        history.remember(store);
        int base = store.add_asset(id, command.words[1], command.nums[0], command.nums[1], command.words[2]);
        return "OK DEF " + id + " " + std::to_string(base);
    }
    if (command.name == "ADD") {
        const std::string &deco_id = command.words[0];
        const std::string &asset_id = command.words[1];
        if (store.decos.find(deco_id) != store.decos.end()) {
            return "ERR DUP";
        }
        if (store.assets.find(asset_id) == store.assets.end()) {
            return "ERR MISSING";
        }
        history.remember(store);
        int value = store.add_deco(deco_id, asset_id, command.nums[0], command.nums[1], command.nums[2]);
        return "OK ADD " + deco_id + " " + std::to_string(value);
    }
    if (command.name == "MOVE") {
        const std::string &deco_id = command.words[0];
        if (store.decos.find(deco_id) == store.decos.end()) {
            return "ERR MISSING";
        }
        history.remember(store);
        store.move_deco(deco_id, command.nums[0], command.nums[1]);
        return "OK MOVE " + deco_id + " " + std::to_string(command.nums[0]) + " " + std::to_string(command.nums[1]);
    }
    if (command.name == "SCALE") {
        const std::string &deco_id = command.words[0];
        if (store.decos.find(deco_id) == store.decos.end()) {
            return "ERR MISSING";
        }
        history.remember(store);
        int value = store.scale_deco(deco_id, command.nums[0]);
        return "OK SCALE " + deco_id + " " + std::to_string(command.nums[0]) + " " + std::to_string(value);
    }
    if (command.name == "DEL") {
        const std::string &deco_id = command.words[0];
        if (store.decos.find(deco_id) == store.decos.end()) {
            return "ERR MISSING";
        }
        history.remember(store);
        store.delete_deco(deco_id);
        return "OK DEL " + deco_id;
    }
    if (command.name == "UNDO") {
        int count = command.nums[0];
        if (history.depth() < static_cast<std::size_t>(count)) {
            return "ERR UNDO";
        }
        if (!history.undo(store, count)) {
            return "ERR UNDO";
        }
        return "OK UNDO " + std::to_string(count);
    }
    return "ERR CMD";
}
