"use strict";

// Bounded snapshot stack that powers single-step rollback.

const MAX_HISTORY = 100;

class History {
    constructor() {
        this.frames = [];
    }

    isFull() {
        return this.frames.length >= MAX_HISTORY;
    }

    record(store) {
        const frame = store.snapshot();
        if (this.isFull()) {
            this.frames.shift();
        }
        this.frames.push(frame);
    }

    canUndo() {
        return this.frames.length > 0;
    }

    undo(store) {
        if (this.frames.length === 0) {
            return false;
        }
        const frame = this.frames.pop();
        store.restore(frame);
        return true;
    }

    depth() {
        return this.frames.length;
    }
}

module.exports = { MAX_HISTORY: MAX_HISTORY, History: History };
