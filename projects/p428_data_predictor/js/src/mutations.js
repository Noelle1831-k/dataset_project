"use strict";

const { Row, CAPACITY } = require("./store");

function addRecord(store, history, recordId, x1, x2, y) {
    if (store.find(recordId) !== null) {
        return "ERR DUP";
    }
    if (store.size() >= CAPACITY) {
        return "ERR CAP";
    }
    const row = new Row(recordId, x1, x2, y);
    if (!store.add(row)) {
        return "ERR CAP";
    }
    history.recordAdd(recordId);
    return null;
}

function updateRecord(store, history, recordId, x1, x2, y) {
    const old = store.find(recordId);
    if (old === null) {
        return "ERR ID";
    }
    history.recordUpdate(old);
    const row = new Row(recordId, x1, x2, y);
    if (!store.replace(row)) {
        return "ERR ID";
    }
    return null;
}

function deleteRecord(store, history, recordId) {
    const old = store.find(recordId);
    if (old === null) {
        return "ERR ID";
    }
    history.recordDelete(old);
    const removed = store.remove(recordId);
    if (removed === null) {
        return "ERR ID";
    }
    return null;
}

function transitionReply(error) {
    return error === null ? "OK" : error;
}

module.exports = {
    addRecord,
    updateRecord,
    deleteRecord,
    transitionReply,
};
