#include "app.hpp"

using namespace std;

namespace mutations {

bool swapSlots(Puzzle *puzzle, int first, int second) {
    if (first == second) {
        return false;
    }
    history::record(puzzle, "swap", first, second, 0);
    int saved = puzzle->slots[first];
    puzzle->slots[first] = puzzle->slots[second];
    puzzle->slots[second] = saved;
    return true;
}

bool rotatePiece(Puzzle *puzzle, int slot, int degrees) {
    if (degrees != 90 && degrees != 180 && degrees != 270) {
        return false;
    }
    int piece = puzzle->slots[slot];
    history::record(puzzle, "rotate", slot, 0, degrees);
    puzzle->rotations[piece] = (puzzle->rotations[piece] + degrees) % 360;
    return true;
}

Hint findHint(Puzzle *puzzle) {
    for (int slot = 0; slot < puzzle->n; slot += 1) {
        if (puzzle->slots[slot] == slot) {
            int piece = puzzle->slots[slot];
            int rotation = puzzle->rotations[piece];
            if (rotation != 0) {
                return Hint("rotate", slot, 0, 40);
            }
        }
    }
    int bestGain = 0;
    int bestFirst = -1;
    int bestSecond = -1;
    for (int first = 0; first < puzzle->n; first += 1) {
        for (int second = first + 1; second < puzzle->n; second += 1) {
            int before = analytics::slotPoints(puzzle, first);
            before += analytics::slotPoints(puzzle, second);
            int pieceA = puzzle->slots[first];
            int pieceB = puzzle->slots[second];
            int after = analytics::piecePoints(puzzle, pieceB, first);
            after += analytics::piecePoints(puzzle, pieceA, second);
            int gain = after - before;
            if (gain > bestGain) {
                bestGain = gain;
                bestFirst = first;
                bestSecond = second;
            }
        }
    }
    if (bestFirst >= 0) {
        return Hint("swap", bestFirst, bestSecond, bestGain);
    }
    return Hint("none", 0, 0, 0);
}

int solvePuzzle(Puzzle *puzzle) {
    int moves = 0;
    for (int slot = 0; slot < puzzle->n; slot += 1) {
        int piece = puzzle->slots[slot];
        int rotation = puzzle->rotations[piece];
        if (rotation != 0) {
            rotatePiece(puzzle, slot, (360 - rotation) % 360);
            moves += 1;
        }
    }
    for (int target = 0; target < puzzle->n; target += 1) {
        if (puzzle->slots[target] == target) {
            continue;
        }
        int found = target + 1;
        while (found < puzzle->n && puzzle->slots[found] != target) {
            found += 1;
        }
        if (found < puzzle->n) {
            swapSlots(puzzle, target, found);
            moves += 1;
        }
    }
    return moves;
}

}
