"use strict";

const domain = require("./domain");

function createRegistry() {
    const items = new Map();
    const capacity = 512;

    function add(experiment) {
        if (items.has(experiment.ident) || items.size >= capacity) return false;
        items.set(experiment.ident, experiment);
        return true;
    }

    function get(ident) {
        return items.get(ident);
    }

    function put(experiment) {
        items.set(experiment.ident, experiment);
    }

    function all() {
        return Array.from(items.values());
    }

    function count() {
        return items.size;
    }

    function visibleCount() {
        let total = 0;
        for (const experiment of items.values()) {
            if (experiment.status !== domain.STATUS_REMOVED) total += 1;
        }
        return total;
    }

    return { add, get, put, all, count, visibleCount, capacity };
}

module.exports = { createRegistry };
