"use strict";

const { MAX_HISTORY } = require("./store");

class History {
    constructor() {
        this.snapshots = [];
    }

    size() {
        return this.snapshots.length;
    }

    isEmpty() {
        return this.snapshots.length === 0;
    }

    remaining() {
        return this.snapshots.length;
    }

    push(snapshot) {
        if (this.snapshots.length >= MAX_HISTORY) {
            this.snapshots.shift();
        }
        this.snapshots.push(snapshot);
    }

    pop() {
        if (this.isEmpty()) {
            return null;
        }
        return this.snapshots.pop();
    }

    clear() {
        this.snapshots = [];
    }
}

module.exports = { History };
