"use strict";

const MAX_HISTORY = 256;

class History {
    constructor() {
        this.entries = [];
    }

    depth() {
        return this.entries.length;
    }

    isEmpty() {
        return this.entries.length === 0;
    }

    trim() {
        while (this.entries.length > MAX_HISTORY) {
            this.entries.shift();
        }
    }

    record(action, store) {
        this.entries.push({ action, snapshot: store.snapshot() });
        this.trim();
    }

    undo(store) {
        if (this.entries.length === 0) {
            return null;
        }
        const entry = this.entries.pop();
        store.restore(entry.snapshot);
        return entry.action;
    }

    clear() {
        this.entries = [];
    }
}

module.exports = { MAX_HISTORY, History };
