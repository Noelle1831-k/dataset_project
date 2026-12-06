#include "app.hpp"

using namespace std;

int find_index(const App &app, int id) {
    int index = 0;
    while (index < (int)app.records.size()) {
        if (app.records[index].id == id) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Entry *by_id(App &app, int id) {
    int index = find_index(app, id);
    if (index < 0) {
        return NULL;
    }
    return &app.records[index];
}

bool append_record(App &app, const Entry &item) {
    if ((int)app.records.size() >= MAX_ENTRIES) {
        return false;
    }
    app.records.push_back(item);
    return true;
}

void remove_at(App &app, int index) {
    if (index < 0 || index >= (int)app.records.size()) {
        return;
    }
    app.records.erase(app.records.begin() + index);
}

int record_count(const App &app) {
    return (int)app.records.size();
}
