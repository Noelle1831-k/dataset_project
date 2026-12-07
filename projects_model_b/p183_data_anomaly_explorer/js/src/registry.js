"use strict";

const { MAX_DATASETS } = require("./domain");

function createRegistry() {
    const items = new Map();

    function get(ident) {
        return items.has(ident) ? items.get(ident) : null;
    }

    function put(dataset) {
        if (!items.has(dataset.ident) && items.size >= MAX_DATASETS) {
            throw new Error("FULL");
        }
        items.set(dataset.ident, dataset);
    }

    function remove(ident) {
        if (!items.has(ident)) return null;
        const dataset = items.get(ident);
        items.delete(ident);
        return dataset;
    }

    function contains(ident) {
        return items.has(ident);
    }

    function count() {
        return items.size;
    }

    function all() {
        return Array.from(items.values());
    }

    function sortedIds() {
        return Array.from(items.keys()).sort();
    }

    return { get, put, remove, contains, count, all, sortedIds };
}

module.exports = { createRegistry };
