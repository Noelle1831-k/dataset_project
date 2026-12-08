#include "common.hpp"
using namespace std;
using namespace engine;

string engine::evaluateMetrics(const vector<vector<int>> &mask,
                               const vector<Shape> &shapes, int placed) {
    vector<string> targetCells = scanSilhouette(mask);
    int target = static_cast<int>(targetCells.size());
    set<string> occupied = collectCells(shapes);
    set<string> targetSet(targetCells.begin(), targetCells.end());
    int covered = 0;
    for (const string &cell : targetCells) {
        if (occupied.find(cell) != occupied.end()) {
            ++covered;
        }
    }
    int overshoot = 0;
    for (const string &cell : occupied) {
        if (targetSet.find(cell) == targetSet.end()) {
            ++overshoot;
        }
    }
    int missing = target - covered;
    int raw = 1000 * covered - 600 * overshoot - 200 * missing;
    int score = 0;
    if (raw > 0) {
        score = min(1000, raw / target);
    }
    int solved = covered == target && overshoot == 0 && missing == 0 ? 1 : 0;
    return "OK EVAL score=" + to_string(score) + " covered=" + to_string(covered) +
        " target=" + to_string(target) + " overshoot=" + to_string(overshoot) +
        " missing=" + to_string(missing) + " placed=" + to_string(placed) +
        " solved=" + to_string(solved);
}

string engine::shapeLine(const Shape &shape) {
    return "SHAPE id=" + shape.id + " kind=" + string(1, shape.kind) +
        " rot=" + to_string(shape.rot) + " flip=" + to_string(shape.flip) +
        " x=" + to_string(shape.x) + " y=" + to_string(shape.y) +
        " cells=" + to_string(shape.n);
}

vector<string> engine::renderState(int rows, int cols,
                                   const vector<vector<int>> &mask,
                                   const vector<Shape> &shapes, int turn,
                                   int history) {
    vector<string> lines;
    lines.push_back("STATE rows=" + to_string(rows) + " cols=" + to_string(cols) +
        " target=" + to_string(targetCount(mask)) + " placed=" +
        to_string(static_cast<int>(shapes.size())) + " turn=" + to_string(turn) +
        " history=" + to_string(history));
    for (const Shape &shape : shapes) {
        lines.push_back(shapeLine(shape));
    }
    return lines;
}
