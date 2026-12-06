#include "app.hpp"

Record makeRecord(const std::string &id, const std::string &cat, int level,
                  const std::string &text, int mastery) {
    Record rec;
    rec.id = id;
    rec.cat = cat;
    rec.level = level;
    rec.text = text;
    rec.mastery = mastery;
    return rec;
}

int recordCost(const Record &rec) {
    return rec.level * 20 + static_cast<int>(rec.text.size());
}

std::string recordLine(const Record &rec) {
    std::string line = rec.id;
    line += " ";
    line += rec.cat;
    line += " ";
    line += std::to_string(rec.level);
    line += " ";
    line += std::to_string(rec.mastery);
    line += " ";
    line += rec.text;
    return line;
}

const Record *findRecord(const Store &store, const std::string &id) {
    std::map<std::string, Record>::const_iterator it = store.records.find(id);
    if (it == store.records.end()) {
        return NULL;
    }
    return &it->second;
}

void putRecord(Store &store, const Record &rec) {
    store.records[rec.id] = rec;
}

bool dropRecord(Store &store, const std::string &id) {
    std::map<std::string, Record>::iterator it = store.records.find(id);
    if (it == store.records.end()) {
        return false;
    }
    store.records.erase(it);
    return true;
}

std::vector<std::string> sortedIds(const Store &store) {
    std::vector<std::string> ids;
    std::map<std::string, Record>::const_iterator it = store.records.begin();
    while (it != store.records.end()) {
        ids.push_back(it->first);
        ++it;
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

int storeSize(const Store &store) {
    int total = 0;
    std::map<std::string, Record>::const_iterator it = store.records.begin();
    while (it != store.records.end()) {
        total += 1;
        ++it;
    }
    return total;
}

Image imageOf(const Record *rec) {
    Image image;
    if (rec == NULL) {
        image.present = false;
        return image;
    }
    image.present = true;
    image.rec = *rec;
    return image;
}

void restoreImage(Store &store, const std::string &id, const Image &image) {
    if (!image.present) {
        store.records.erase(id);
        return;
    }
    store.records[id] = image.rec;
}
