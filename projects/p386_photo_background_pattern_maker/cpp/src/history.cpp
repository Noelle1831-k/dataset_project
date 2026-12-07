#include "app.hpp"

void push_entry(App &app, const UndoEntry &entry) {
    if ((int)app.history.size() >= MAX_HISTORY) {
        app.history.erase(app.history.begin());
    }
    app.history.push_back(entry);
}

void record_layer_add(App &app, const Layer &layer) {
    UndoEntry entry;
    entry.kind = "layer";
    entry.id = layer.id;
    push_entry(app, entry);
}

void record_elem_add(App &app, const Elem &elem) {
    UndoEntry entry;
    entry.kind = "elem";
    entry.id = elem.id;
    push_entry(app, entry);
}

void record_move(App &app, const Elem &elem, int ox, int oy) {
    UndoEntry entry;
    entry.kind = "move";
    entry.id = elem.id;
    entry.x = ox;
    entry.y = oy;
    push_entry(app, entry);
}

void record_elem_del(App &app, const Elem &elem, int pos) {
    UndoEntry entry;
    entry.kind = "del_elem";
    entry.elem = elem;
    entry.pos = pos;
    push_entry(app, entry);
}

void record_layer_del(App &app, const Layer &layer, int pos, const vector<Elem> &elems, const vector<int> &positions) {
    UndoEntry entry;
    entry.kind = "del_layer";
    entry.layer = layer;
    entry.pos = pos;
    entry.elems = elems;
    entry.positions = positions;
    push_entry(app, entry);
}

bool undo(App &app, string &label) {
    if (app.history.empty()) {
        return false;
    }
    UndoEntry entry = app.history.back();
    app.history.pop_back();
    if (entry.kind == "layer") {
        remove_layer(app, entry.id);
        label = "LAYER " + to_string(entry.id);
        return true;
    }
    if (entry.kind == "elem") {
        remove_elem(app, entry.id);
        label = "ELEM " + to_string(entry.id);
        return true;
    }
    if (entry.kind == "move") {
        int idx = find_elem(app, entry.id);
        if (idx >= 0) {
            app.elems[idx].x = entry.x;
            app.elems[idx].y = entry.y;
        }
        label = "MOVE " + to_string(entry.id);
        return true;
    }
    if (entry.kind == "del_elem") {
        insert_elem(app, entry.pos, entry.elem);
        label = "DEL ELEM " + to_string(entry.elem.id);
        return true;
    }
    if (entry.kind == "del_layer") {
        for (size_t k = 0; k < entry.elems.size(); k++) {
            insert_elem(app, entry.positions[k], entry.elems[k]);
        }
        insert_layer(app, entry.pos, entry.layer);
        label = "DEL LAYER " + to_string(entry.layer.id);
        return true;
    }
    return false;
}

vector<string> handle_undo(App &app, const vector<string> &toks) {
    if (toks.size() != 1) {
        return {"ERR SYNTAX"};
    }
    string label;
    if (!undo(app, label)) {
        return {"ERR EMPTY"};
    }
    return {"OK UNDO " + label};
}
