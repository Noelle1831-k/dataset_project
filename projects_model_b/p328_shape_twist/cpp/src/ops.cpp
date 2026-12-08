#include "common.hpp"
using namespace std;
using namespace engine;

Snapshot Engine::snapshot() const {
    Snapshot snap;
    snap.rows = rows;
    snap.cols = cols;
    snap.turn = turn;
    snap.mask = mask;
    snap.shapes = registry.shapes;
    return snap;
}

void Engine::restore(const Snapshot &snap) {
    rows = snap.rows;
    cols = snap.cols;
    turn = snap.turn;
    mask = snap.mask;
    registry.shapes = snap.shapes;
    initialized = true;
}

string Engine::initialize(int nextRows, int nextCols,
                          const vector<vector<int>> &nextMask) {
    initialized = true;
    rows = nextRows;
    cols = nextCols;
    mask = nextMask;
    registry.clear();
    journal.clear();
    turn = 0;
    return "OK INIT rows=" + to_string(rows) + " cols=" + to_string(cols) +
        " target=" + to_string(targetCount(mask));
}

string Engine::place(const string &id, char kind, int rot, int flip, int x, int y) {
    if (!isKind(kind)) {
        return "ERR KIND";
    }
    vector<Cell> cells = shapeCells(kind, rot, flip, x, y);
    if (!cellsInBounds(cells, rows, cols)) {
        return "ERR BOUNDS";
    }
    if (registry.find(id) != nullptr) {
        return "ERR DUP_ID";
    }
    if (registry.collides(cells, "")) {
        return "ERR COLLISION";
    }
    journal.record(snapshot());
    Shape shape;
    shape.id = id;
    shape.kind = kind;
    shape.rot = rot;
    shape.flip = flip;
    shape.x = x;
    shape.y = y;
    shape.cells = cells;
    shape.n = static_cast<int>(cells.size());
    registry.add(shape);
    ++turn;
    return "OK PLACE id=" + id + " cells=" + to_string(shape.n) +
        " used=" + to_string(registry.usedCells()) + " turn=" + to_string(turn);
}

string Engine::twist(const string &id, bool hasRot, int rot, bool hasFlip, int flip) {
    Shape *shape = registry.find(id);
    if (shape == nullptr) {
        return "ERR NOT_FOUND";
    }
    int nextRot = hasRot ? rot : shape->rot;
    int nextFlip = hasFlip ? flip : shape->flip;
    vector<Cell> cells = shapeCells(shape->kind, nextRot, nextFlip, shape->x, shape->y);
    if (!cellsInBounds(cells, rows, cols)) {
        return "ERR BOUNDS";
    }
    if (registry.collides(cells, id)) {
        return "ERR COLLISION";
    }
    journal.record(snapshot());
    shape->rot = nextRot;
    shape->flip = nextFlip;
    shape->cells = cells;
    shape->n = static_cast<int>(cells.size());
    ++turn;
    return "OK TWIST id=" + id + " rot=" + to_string(nextRot) +
        " flip=" + to_string(nextFlip) + " cells=" + to_string(shape->n) +
        " used=" + to_string(registry.usedCells()) + " turn=" + to_string(turn);
}

string Engine::remove(const string &id) {
    Shape *shape = registry.find(id);
    if (shape == nullptr) {
        return "ERR NOT_FOUND";
    }
    int freed = shape->n;
    journal.record(snapshot());
    registry.remove(id);
    ++turn;
    return "OK REMOVE id=" + id + " freed=" + to_string(freed) +
        " placed=" + to_string(registry.count()) + " turn=" + to_string(turn);
}

string Engine::evaluate() const {
    return evaluateMetrics(mask, registry.sortedShapes(), registry.count());
}

string Engine::undo(int steps) {
    Snapshot chosen;
    int applied = 0;
    if (!journal.rollback(steps, chosen, applied)) {
        return "ERR EMPTY";
    }
    restore(chosen);
    return "OK UNDO applied=" + to_string(applied) + " turn=" + to_string(turn) +
        " placed=" + to_string(registry.count());
}

vector<string> Engine::stateLines() const {
    return renderState(rows, cols, mask, registry.sortedShapes(), turn, journal.depth());
}
