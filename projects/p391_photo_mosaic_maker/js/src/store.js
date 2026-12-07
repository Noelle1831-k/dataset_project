"use strict";

const MAX_SIDE = 96;

class Tile {
    constructor(tid, color, width, height, focus) {
        this.tid = tid;
        this.color = color;
        this.width = width;
        this.height = height;
        this.focus = focus;
    }
}

class Canvas {
    constructor(width, height, style = 0) {
        this.width = width;
        this.height = height;
        this.style = style;
        this.colors = [];
        this.owners = [];
        for (let row = 0; row < height; row += 1) {
            const colorRow = [];
            const ownerRow = [];
            for (let col = 0; col < width; col += 1) {
                colorRow.push(0);
                ownerRow.push(0);
            }
            this.colors.push(colorRow);
            this.owners.push(ownerRow);
        }
        this.tiles = [];
        this.tileIndex = new Map();
        this.history = [];
    }
}

class Engine {
    constructor() {
        this.canvas = null;
    }

    reset(width, height, style) {
        this.canvas = new Canvas(width, height, style);
        return this.canvas;
    }

    hasCanvas() {
        return this.canvas !== null;
    }

    tileCount() {
        return this.canvas === null ? 0 : this.canvas.tiles.length;
    }
}

module.exports = { MAX_SIDE, Tile, Canvas, Engine };
