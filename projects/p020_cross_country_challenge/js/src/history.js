"use strict";

const { parseInteger } = require("./parser");

const MAX_HISTORY = 1024;

class History {
    constructor() {
        this.snapshots = [];
    }

    depth() {
        return this.snapshots.length;
    }

    push(race) {
        if (this.snapshots.length >= MAX_HISTORY) {
            return false;
        }
        this.snapshots.push(race.clone());
        return true;
    }

    undo(args) {
        if (args.length !== 1) {
            return { message: "ERR ARG_COUNT", restored: null };
        }
        const count = parseInteger(args[0]);
        if (count === null) {
            return { message: "ERR TYPE", restored: null };
        }
        if (count < 1 || count > this.snapshots.length) {
            return { message: "ERR UNDO_RANGE", restored: null };
        }
        const target = this.snapshots[this.snapshots.length - count];
        this.snapshots.splice(this.snapshots.length - count, count);
        const depth = this.snapshots.length;
        if (!target.initialized) {
            return {
                message: "OK UNDO " + count + " 0 0 " + depth,
                restored: target,
            };
        }
        return {
            message: "OK UNDO " + count + " " + target.clock + " " +
                target.vehicles.size + " " + depth,
            restored: target,
        };
    }
}

module.exports = { MAX_HISTORY, History };
