#include "app.hpp"

std::vector<std::string> do_add(Store &store, History &history,
                                const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 4) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (!valid_id(args[0])) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    if (!valid_kind(args[1])) {
        out.push_back("ERR BAD_KIND");
        return out;
    }
    int risk = 0;
    if (!parse_bounded(args[2], 0, 100, risk)) {
        out.push_back("ERR BAD_RISK");
        return out;
    }
    if (!valid_name(args[3])) {
        out.push_back("ERR BAD_NAME");
        return out;
    }
    if (store.find(args[0]) != 0) {
        out.push_back("ERR DUPLICATE");
        return out;
    }
    Item item;
    item.id = args[0];
    item.kind = args[1];
    item.risk = risk;
    item.obs = 0;
    item.status = "open";
    item.name = args[3];
    store.insert(item);
    Record rec;
    rec.action = "ADD";
    rec.id = item.id;
    rec.risk = 0;
    rec.obs = 0;
    history.push(rec);
    out.push_back("OK ADD " + item.id);
    return out;
}

std::vector<std::string> do_observe(Store &store, History &history,
                                    const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 2) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (!valid_id(args[0])) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    int delta = 0;
    if (!parse_bounded(args[1], -50, 50, delta)) {
        out.push_back("ERR BAD_DELTA");
        return out;
    }
    Item *item = store.find(args[0]);
    if (item == 0) {
        out.push_back("ERR NOENT");
        return out;
    }
    if (item->status != "open") {
        out.push_back("ERR BADSTATE");
        return out;
    }
    Record rec;
    rec.action = "OBSERVE";
    rec.id = item->id;
    rec.risk = item->risk;
    rec.obs = item->obs;
    rec.status = item->status;
    history.push(rec);
    item->obs += 1;
    item->risk += delta;
    if (item->risk < 0) {
        item->risk = 0;
    } else if (item->risk > 100) {
        item->risk = 100;
    }
    if (item->risk >= 90) {
        item->status = "quarantined";
        out.push_back("OK OBSERVE " + item->id + " quarantine");
        return out;
    }
    out.push_back("OK OBSERVE " + item->id + " " + std::to_string(item->risk));
    return out;
}

std::vector<std::string> do_quarantine(Store &store, History &history,
                                       const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (!valid_id(args[0])) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    Item *item = store.find(args[0]);
    if (item == 0) {
        out.push_back("ERR NOENT");
        return out;
    }
    if (item->status != "open") {
        out.push_back("ERR BADSTATE");
        return out;
    }
    Record rec;
    rec.action = "QUARANTINE";
    rec.id = item->id;
    rec.risk = item->risk;
    rec.obs = item->obs;
    rec.status = item->status;
    history.push(rec);
    item->status = "quarantined";
    out.push_back("OK QUARANTINE " + item->id);
    return out;
}

std::vector<std::string> do_purge(Store &store, History &history,
                                  const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    int threshold = 0;
    if (!parse_bounded(args[0], 0, 100, threshold)) {
        out.push_back("ERR BAD_THRESHOLD");
        return out;
    }
    Record rec;
    rec.action = "PURGE";
    std::vector<std::string> keys = store.ordered_ids();
    for (std::size_t i = 0; i < keys.size(); ++i) {
        Item *item = store.find(keys[i]);
        if (item->status != "removed" && item->risk >= threshold) {
            rec.touched.push_back(std::make_pair(item->id, item->status));
        }
    }
    if (!rec.touched.empty()) {
        history.push(rec);
        for (std::size_t i = 0; i < rec.touched.size(); ++i) {
            Item *item = store.find(rec.touched[i].first);
            item->status = "removed";
        }
    }
    out.push_back("OK PURGE " + std::to_string(rec.touched.size()));
    return out;
}
