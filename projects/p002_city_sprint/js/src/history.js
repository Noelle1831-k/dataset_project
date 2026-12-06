"use strict";

const store = require("./store");

const MAX_HISTORY = 32;

class History {
    constructor() {
        this.entries = [];
    }

    clear() {
        this.entries = [];
    }

    record(state, kind) {
        if (this.entries.length >= MAX_HISTORY) {
            this.entries.shift();
        }
        this.entries.push({ kind, snapshot: store.copyState(state) });
    }

    undo(state) {
        if (this.entries.length === 0) {
            return null;
        }
        const entry = this.entries.pop();
        store.restoreState(state, entry.snapshot);
        return entry.kind;
    }

    size() {
        return this.entries.length;
    }

    isEmpty() {
        return this.entries.length === 0;
    }
}

module.exports = { History, MAX_HISTORY };
