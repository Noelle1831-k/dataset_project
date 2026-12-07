"use strict";

class Level {
    constructor(ident, rows, cols, cells) {
        this.id = ident;
        this.rows = rows;
        this.cols = cols;
        this.grid = cells.map((row) => row.split(""));
        this.px = 0;
        this.py = 0;
        this.status = "PLAYING";
        this.moves = 0;
        this.score = 0;
        this.stars = 0;
        this.traps = 0;
        this.history = [];
    }
}

class Store {
    constructor() {
        this.levels = [];
        this.maxLevels = 50;
    }

    find(ident) {
        return this.levels.find((level) => level.id === ident);
    }

    count() {
        return this.levels.length;
    }

    add(ident, rows, cols, cells) {
        if (this.find(ident) !== undefined) {
            return "EXISTS";
        }
        if (this.levels.length >= this.maxLevels) {
            return "LIMIT";
        }
        let players = 0;
        let exits = 0;
        let px = 0;
        let py = 0;
        for (let y = 0; y < rows; y += 1) {
            for (let x = 0; x < cols; x += 1) {
                const ch = cells[y][x];
                if (ch === "P") {
                    players += 1;
                    px = x;
                    py = y;
                } else if (ch === "E") {
                    exits += 1;
                }
            }
        }
        if (players !== 1 || exits !== 1) {
            return "BAD_LEVEL";
        }
        const level = new Level(ident, rows, cols, cells);
        level.px = px;
        level.py = py;
        this.levels.push(level);
        return null;
    }

    delete(ident) {
        const index = this.levels.findIndex((level) => level.id === ident);
        if (index < 0) {
            return false;
        }
        this.levels.splice(index, 1);
        return true;
    }
}

module.exports = { Level, Store };
