#include "app.h"

void history_record(Puzzle *puzzle, int kind, int first, int second, int degrees) {
    if (puzzle->history_length >= MAX_HISTORY) {
        return;
    }
    puzzle->history[puzzle->history_length].kind = kind;
    puzzle->history[puzzle->history_length].first = first;
    puzzle->history[puzzle->history_length].second = second;
    puzzle->history[puzzle->history_length].degrees = degrees;
    puzzle->history_length += 1;
}

int history_normalize(int angle) {
    int result = angle % 360;
    if (result < 0) {
        result += 360;
    }
    return result;
}

int history_undo(Puzzle *puzzle, int steps) {
    int count;
    if (steps < 0 || steps > puzzle->history_length) {
        return -1;
    }
    for (count = 0; count < steps; count += 1) {
        int index = puzzle->history_length - 1;
        Action action = puzzle->history[index];
        puzzle->history_length -= 1;
        if (action.kind == HIST_SWAP) {
            int saved = puzzle->slots[action.first];
            puzzle->slots[action.first] = puzzle->slots[action.second];
            puzzle->slots[action.second] = saved;
        } else if (action.kind == HIST_ROTATE) {
            int piece = puzzle->slots[action.first];
            puzzle->rotations[piece] = history_normalize(
                puzzle->rotations[piece] - action.degrees);
        }
    }
    return steps;
}
