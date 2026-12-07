"use strict";

const { createBoard, cloneBoard, inBounds, colorAt, clearComponent } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { LexError } = require("./lexer");

function createOperationEngine() {
    const state = { board: null, registry: createRegistry(), journal: createJournal() };
    const requireBoard = () => {
        if (state.board === null) throw new LexError("STATE");
        return state.board;
    };
    return {
        start(rows, cols, level, colors) {
            state.board = createBoard(rows, cols, level, colors);
            state.registry = createRegistry();
            state.journal = createJournal();
            return state.board;
        },
        requireBoard,
        link(r1, c1, r2, c2) {
            const board = requireBoard();
            if (board.moves <= 0) throw new LexError("LIMIT");
            if (!inBounds(board, r1, c1) || !inBounds(board, r2, c2)) throw new LexError("BOUNDS");
            const color = colorAt(board, r1, c1);
            if (color === 0 || color !== colorAt(board, r2, c2)) throw new LexError("COLOR");
            if (Math.abs(r1 - r2) + Math.abs(c1 - c2) !== 1) throw new LexError("ADJ");
            const snapshot = cloneBoard(board);
            const oldScore = board.score;
            const newCombo = board.prevColor === color ? board.combo + 1 : 1;
            const size = clearComponent(board, r1, c1);
            const gain = (30 + board.level * 8 + size * 10 + (board.colors - color) * 3) * newCombo;
            const link = state.registry.add(color, size, gain, newCombo);
            state.journal.record(snapshot, link.id);
            board.score += gain;
            board.moves -= 1;
            board.combo = newCombo;
            board.prevColor = color;
            board.cleared += size;
            return {
                id: link.id, color, size, combo: newCombo, gain, score: board.score,
                moves: board.moves, crossed: oldScore < board.target && board.score >= board.target,
                target: board.target,
            };
        },
        undo(count) {
            requireBoard();
            if (count > state.journal.depth()) throw new LexError("EMPTY");
            for (let index = 0; index < count; index += 1) {
                state.board = state.journal.replay(state.registry);
            }
            return {
                count, depth: state.journal.depth(), score: state.board.score, moves: state.board.moves,
            };
        },
        get board() { return state.board; },
        get registry() { return state.registry; },
        get journal() { return state.journal; },
    };
}

module.exports = { createOperationEngine };
