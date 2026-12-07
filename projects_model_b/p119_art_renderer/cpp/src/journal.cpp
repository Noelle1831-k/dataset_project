#include "common.hpp"

using namespace std;
using namespace engine;

void jrn::record(Journal &journal, const string &kind, const string &id, const Layer *prev) {
    Undo undo;
    undo.kind = kind;
    undo.id = id;
    if (prev != nullptr) {
        undo.a = prev->strokes;
        undo.b = prev->intensity;
        undo.c = prev->palette;
        undo.d = prev->filterCount;
        undo.e = prev->filterTotal;
    }
    journal.entries.push_back(undo);
}

i64 jrn::depth(const Journal &journal) {
    return static_cast<i64>(journal.entries.size());
}

Status jrn::rollback(Registry &registry, Journal &journal, i64 steps, i64 &undone) {
    const i64 available = static_cast<i64>(journal.entries.size());
    if (steps < 1 || steps > available) {
        return Status::Range;
    }
    undone = 0;
    while (undone < steps) {
        Undo undo = journal.entries.back();
        journal.entries.pop_back();
        if (undo.kind == "CREATE") {
            reg::drop(registry, undo.id);
        } else {
            Layer *layer = reg::find(registry, undo.id);
            if (layer != nullptr && undo.kind == "REMOVE") {
                layer->live = true;
            } else if (layer != nullptr) {
                layer->strokes = undo.a;
                layer->intensity = undo.b;
                layer->palette = undo.c;
                layer->filterCount = undo.d;
                layer->filterTotal = undo.e;
            }
        }
        undone += 1;
    }
    return Status::Ok;
}
