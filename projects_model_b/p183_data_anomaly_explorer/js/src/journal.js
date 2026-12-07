"use strict";

const { cloneDataset } = require("./domain");

function createJournal() {
    const entries = [];

    function recordCreate(ident) {
        entries.push({ kind: "CREATE", ident, snapshot: null });
    }

    function recordUpdate(dataset) {
        entries.push({ kind: "UPDATE", ident: dataset.ident, snapshot: cloneDataset(dataset) });
    }

    function recordRemove(dataset) {
        entries.push({ kind: "REMOVE", ident: dataset.ident, snapshot: cloneDataset(dataset) });
    }

    function count() {
        return entries.length;
    }

    function rollback(registry, steps) {
        if (steps < 1 || steps > entries.length) return -1;
        let restored = 0;
        while (restored < steps) {
            const entry = entries.pop();
            if (entry.kind === "CREATE") {
                registry.remove(entry.ident);
            } else {
                registry.put(entry.snapshot);
            }
            restored += 1;
        }
        return restored;
    }

    function latestIdent() {
        return entries.length ? entries[entries.length - 1].ident : null;
    }

    return { recordCreate, recordUpdate, recordRemove, count, rollback, latestIdent };
}

module.exports = { createJournal };
