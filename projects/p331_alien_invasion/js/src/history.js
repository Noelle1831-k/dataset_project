"use strict";

const { cloneAliens } = require("./store");

class Snapshot {
    constructor(game) {
        this.base = game.base;
        this.energy = game.energy;
        this.ammo = game.ammo;
        this.capacity = game.capacity;
        this.aliens = cloneAliens(game.aliens);
        this.kills = game.kills;
        this.breaches = game.breaches;
        this.score = game.score;
        this.over = game.over;
    }
}

class UndoStack {
    constructor(limit) {
        this.limit = limit || 32;
        this.items = [];
    }

    clear() {
        this.items = [];
    }

    capture(game) {
        return new Snapshot(game);
    }

    push(snapshot) {
        this.items.push(snapshot);
        if (this.items.length > this.limit) {
            this.items.shift();
        }
    }

    undo(game) {
        if (this.items.length === 0) {
            return false;
        }
        const snapshot = this.items.pop();
        game.base = snapshot.base;
        game.energy = snapshot.energy;
        game.ammo = snapshot.ammo;
        game.capacity = snapshot.capacity;
        game.aliens = cloneAliens(snapshot.aliens);
        game.kills = snapshot.kills;
        game.breaches = snapshot.breaches;
        game.score = snapshot.score;
        game.over = snapshot.over;
        return true;
    }
}

function undo(game, stack) {
    if (!stack.undo(game)) {
        return "ERR HIST";
    }
    return `OK UNDO depth=${stack.items.length}`;
}

module.exports = { Snapshot, UndoStack, undo };
