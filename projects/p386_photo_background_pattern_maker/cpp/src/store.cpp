#include "app.hpp"

int find_layer(const App &app, int lid) {
    for (size_t i = 0; i < app.layers.size(); i++) {
        if (app.layers[i].id == lid) {
            return (int)i;
        }
    }
    return -1;
}

int find_elem(const App &app, int eid) {
    for (size_t i = 0; i < app.elems.size(); i++) {
        if (app.elems[i].id == eid) {
            return (int)i;
        }
    }
    return -1;
}

bool add_layer(App &app, const Layer &layer) {
    if ((int)app.layers.size() >= MAX_LAYERS) {
        return false;
    }
    app.layers.push_back(layer);
    return true;
}

bool add_elem(App &app, const Elem &elem) {
    if ((int)app.elems.size() >= MAX_ELEMS) {
        return false;
    }
    app.elems.push_back(elem);
    return true;
}

void insert_layer(App &app, int pos, const Layer &layer) {
    if (pos < 0 || pos > (int)app.layers.size()) {
        pos = (int)app.layers.size();
    }
    app.layers.insert(app.layers.begin() + pos, layer);
}

void insert_elem(App &app, int pos, const Elem &elem) {
    if (pos < 0 || pos > (int)app.elems.size()) {
        pos = (int)app.elems.size();
    }
    app.elems.insert(app.elems.begin() + pos, elem);
}

bool remove_elem(App &app, int eid) {
    int idx = find_elem(app, eid);
    if (idx < 0) {
        return false;
    }
    app.elems.erase(app.elems.begin() + idx);
    return true;
}

int remove_layer(App &app, int lid) {
    int idx = find_layer(app, lid);
    if (idx < 0) {
        return -1;
    }
    int removed = 0;
    vector<Elem> keep;
    for (size_t i = 0; i < app.elems.size(); i++) {
        if (app.elems[i].layer == lid) {
            removed++;
        } else {
            keep.push_back(app.elems[i]);
        }
    }
    app.elems = keep;
    app.layers.erase(app.layers.begin() + idx);
    return removed;
}
