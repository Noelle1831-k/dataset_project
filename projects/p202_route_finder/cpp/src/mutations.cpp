#include "app.hpp"

using namespace std;

string add_road(Store &store, vector<HistoryEntry> &history, const Road &road) {
    if (road.a == road.b) {
        return "DOMAIN";
    }
    if (store.get(road.id) != nullptr) {
        return "DUPLICATE";
    }
    if (store.count() >= 2000) {
        return "LIMIT";
    }
    store.put(road);
    record_action(history, "ADD", road);
    return "";
}

string update_road(Store &store, vector<HistoryEntry> &history, const Road &update) {
    Road *road = store.get(update.id);
    if (road == nullptr) {
        return "NOT_FOUND";
    }
    Road previous = *road;
    road->distance = update.distance;
    road->traffic = update.traffic;
    road->quality = update.quality;
    record_action(history, "UPDATE", previous);
    return "";
}

string delete_road(Store &store, vector<HistoryEntry> &history, const string &id) {
    Road *road = store.get(id);
    if (road == nullptr) {
        return "NOT_FOUND";
    }
    Road previous = *road;
    store.remove(id);
    record_action(history, "DELETE", previous);
    return "";
}
