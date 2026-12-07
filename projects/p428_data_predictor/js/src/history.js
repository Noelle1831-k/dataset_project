"use strict";

const { cloneRow } = require("./store");

class History {
    constructor() {
        this.actions = [];
    }

    depth() {
        return this.actions.length;
    }

    recordAdd(recordId) {
        this.actions.push({ kind: "add", id: recordId, row: null });
    }

    recordUpdate(oldRow) {
        this.actions.push({ kind: "update", id: oldRow.id, row: cloneRow(oldRow) });
    }

    recordDelete(oldRow) {
        this.actions.push({ kind: "delete", id: oldRow.id, row: cloneRow(oldRow) });
    }

    undo(store) {
        if (this.actions.length === 0) {
            return "ERR HISTORY";
        }
        const action = this.actions.pop();
        if (action.kind === "add") {
            return store.remove(action.id) === null ? "ERR STATE" : "OK";
        }
        if (action.kind === "update") {
            return store.replace(cloneRow(action.row)) ? "OK" : "ERR STATE";
        }
        if (action.kind === "delete") {
            return store.add(cloneRow(action.row)) ? "OK" : "ERR STATE";
        }
        return "ERR STATE";
    }
}

function makeHistory() {
    return new History();
}

module.exports = { History, makeHistory };
