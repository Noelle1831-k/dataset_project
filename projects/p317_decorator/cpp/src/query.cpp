#include "app.hpp"

std::string format_record(const DecoRecord &record) {
    return "D " + record.id + " " + record.asset + " " + record.kind + " " + record.color + " " +
           std::to_string(record.x) + " " + std::to_string(record.y) + " " +
           std::to_string(record.scale) + " " + std::to_string(record.area);
}

std::vector<std::string> listing(const std::vector<DecoRecord> &records) {
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(records.size()));
    for (const auto &record : records) {
        lines.push_back(format_record(record));
    }
    return lines;
}

static bool matches(const DecoRecord &record, const std::string &field, const std::string &value) {
    if (field == "kind") {
        return record.kind == value;
    }
    if (field == "color") {
        return record.color == value;
    }
    return record.asset == value;
}

std::vector<std::string> run_query(const Store &store, const Command &command) {
    const std::string &sub = command.words[0];
    if (sub == "list") {
        return listing(store.all_records());
    }
    if (sub == "filter") {
        const std::string &field = command.words[1];
        const std::string &value = command.words[2];
        if (field == "kind" && !is_kind(value)) {
            return {"ERR KIND"};
        }
        if (field == "color" && !is_color(value)) {
            return {"ERR FORMAT"};
        }
        if (field == "asset" && !is_ident(value)) {
            return {"ERR FORMAT"};
        }
        std::vector<DecoRecord> found;
        for (const auto &record : store.all_records()) {
            if (matches(record, field, value)) {
                found.push_back(record);
            }
        }
        return listing(found);
    }
    if (sub == "box") {
        std::vector<DecoRecord> found;
        for (const std::string &id : store.deco_ids()) {
            const Deco &deco = store.decos.at(id);
            const Asset &asset = store.assets.at(deco.asset);
            if (intersects(asset, deco, command.nums[0], command.nums[1], command.nums[2], command.nums[3])) {
                found.push_back(store.record(id));
            }
        }
        return listing(found);
    }
    if (sub == "find") {
        const std::string &id = command.words[1];
        if (store.decos.find(id) == store.decos.end()) {
            return {"ERR MISSING"};
        }
        return {"DECO " + format_record(store.record(id)).substr(2)};
    }
    return {"ERR CMD"};
}
