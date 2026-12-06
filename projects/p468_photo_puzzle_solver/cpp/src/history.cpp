#include "app.hpp"

using namespace std;

namespace history {

void record(Puzzle *puzzle, const string &kind, int first, int second, int degrees) {
    puzzle->history.push_back(Action(kind, first, second, degrees));
}

int normalize(int angle) {
    int result = angle % 360;
    if (result < 0) {
        result += 360;
    }
    return result;
}

bool undoOne(Puzzle *puzzle) {
    if (puzzle->history.empty()) {
        return false;
    }
    Action action = puzzle->history.back();
    puzzle->history.pop_back();
    if (action.kind == "swap") {
        int saved = puzzle->slots[action.first];
        puzzle->slots[action.first] = puzzle->slots[action.second];
        puzzle->slots[action.second] = saved;
        return true;
    }
    if (action.kind == "rotate") {
        int piece = puzzle->slots[action.first];
        puzzle->rotations[piece] = normalize(puzzle->rotations[piece] - action.degrees);
        return true;
    }
    return false;
}

int undo(Puzzle *puzzle, int steps) {
    if (steps < 0 || steps > static_cast<int>(puzzle->history.size())) {
        return -1;
    }
    for (int count = 0; count < steps; count += 1) {
        undoOne(puzzle);
    }
    return steps;
}

}
