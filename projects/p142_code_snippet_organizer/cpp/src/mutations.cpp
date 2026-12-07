#include "app.hpp"

namespace app {

std::vector<std::string> add_item(Store &store, History &history,
    const std::string &sid, const std::string &lang, int size, int score,
    const std::vector<std::string> &tags) {
    if (store.find(sid) != nullptr) {
        return {"ERR EXISTS"};
    }
    history.record(store, "ADD");
    Snippet item;
    item.sid = sid;
    item.lang = lang;
    item.size = size;
    item.score = score;
    item.uses = 0;
    item.tags = tags;
    store.insert(item);
    return {"OK ADD " + sid + " " + std::to_string(store.count())};
}

std::vector<std::string> modify_item(Store &store, History &history,
    const std::string &sid, int size, int score,
    const std::vector<std::string> &tags) {
    Snippet *item = store.find(sid);
    if (item == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    history.record(store, "MOD");
    item->size = size;
    item->score = score;
    item->tags = tags;
    return {"OK MOD " + sid};
}

std::vector<std::string> use_item(Store &store, History &history,
    const std::string &sid) {
    Snippet *item = store.find(sid);
    if (item == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    history.record(store, "USE");
    item->uses += 1;
    return {"OK USE " + sid + " " + std::to_string(item->uses)};
}

std::vector<std::string> drop_item(Store &store, History &history,
    const std::string &sid) {
    if (store.find(sid) == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    history.record(store, "DROP");
    store.erase(sid);
    return {"OK DROP " + sid + " " + std::to_string(store.count())};
}

}
