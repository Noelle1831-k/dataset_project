"use strict";

const MAX_ASSETS = 128;
const MAX_HISTORY = 1024;

class Asset {
    constructor(id, kind, name, palette, complexity, layer) {
        this.id = id;
        this.kind = kind;
        this.name = name;
        this.palette = palette;
        this.complexity = complexity;
        this.layer = layer;
    }

    score() {
        return this.complexity * 100 + this.palette * 10 + this.layer * 5;
    }

    clone() {
        return new Asset(this.id, this.kind, this.name, this.palette,
            this.complexity, this.layer);
    }
}

class Store {
    constructor() {
        this.assets = new Map();
    }

    count() {
        return this.assets.size;
    }

    contains(id) {
        return this.assets.has(id);
    }

    get(id) {
        return this.assets.get(id);
    }

    insert(asset) {
        this.assets.set(asset.id, asset);
    }

    remove(id) {
        this.assets.delete(id);
    }

    ordered() {
        return Array.from(this.assets.values()).sort((left, right) => left.id - right.id);
    }

    snapshot() {
        const saved = new Map();
        for (const [id, asset] of this.assets) {
            saved.set(id, asset.clone());
        }
        return saved;
    }

    restore(snapshot) {
        this.assets = new Map();
        for (const [id, asset] of snapshot) {
            this.assets.set(id, asset.clone());
        }
    }
}

module.exports = { MAX_ASSETS, MAX_HISTORY, Asset, Store };
