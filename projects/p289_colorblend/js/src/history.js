"use strict";

const MAX_HISTORY = 128;

class History {
    constructor() {
        this.frames = [];
    }

    push(snapshot) {
        if (this.frames.length >= MAX_HISTORY) {
            this.frames.shift();
        }
        this.frames.push(snapshot);
    }

    undo(store) {
        if (this.frames.length === 0) {
            return -1;
        }
        const snapshot = this.frames.pop();
        store.restore(snapshot);
        return this.frames.length;
    }

    clear() {
        this.frames = [];
    }

    depth() {
        return this.frames.length;
    }
}

function undoLast(store, history) {
    const remaining = history.undo(store);
    if (remaining < 0) {
        return "ERR EMPTY";
    }
    return "OK UNDO " + remaining;
}

module.exports = { History, undoLast, MAX_HISTORY };
