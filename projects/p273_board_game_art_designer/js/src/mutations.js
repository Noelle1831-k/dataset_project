"use strict";

const { parseAdd, parseUpdate, parseUndo, parseInteger, inRange, MAX_ID } = require("./parser");
const { Asset, MAX_ASSETS } = require("./store");

function addAsset(store, history, args) {
    const [record, error] = parseAdd(args);
    if (error !== null) {
        return [error];
    }
    if (store.contains(record.id)) {
        return ["ERR DUP"];
    }
    if (store.count() >= MAX_ASSETS) {
        return ["ERR FULL"];
    }
    history.push(store.snapshot());
    store.insert(new Asset(record.id, record.kind, record.name,
        record.palette, record.complexity, record.layer));
    return ["OK ADD " + record.id];
}

function updateAsset(store, history, args) {
    const [parsed, error] = parseUpdate(args);
    if (error !== null) {
        return [error];
    }
    const current = store.get(parsed.id);
    if (current === undefined) {
        return ["ERR NOT_FOUND"];
    }
    history.push(store.snapshot());
    store.insert(new Asset(parsed.id, current.kind, current.name,
        parsed.palette, parsed.complexity, parsed.layer));
    return ["OK UPDATE " + parsed.id];
}

function deleteAsset(store, history, args) {
    if (args.length !== 1) {
        return ["ERR SYNTAX"];
    }
    const id = parseInteger(args[0]);
    if (!inRange(id, 1, MAX_ID)) {
        return ["ERR ID"];
    }
    if (!store.contains(id)) {
        return ["ERR NOT_FOUND"];
    }
    history.push(store.snapshot());
    store.remove(id);
    return ["OK DELETE " + id];
}

function undoCommands(store, history, args) {
    const [count, error] = parseUndo(args);
    if (error !== null) {
        return [error];
    }
    if (history.isEmpty()) {
        return ["ERR NO_HISTORY"];
    }
    let restored = 0;
    while (restored < count && !history.isEmpty()) {
        const snapshot = history.pop();
        store.restore(snapshot);
        restored += 1;
    }
    return ["OK UNDO " + restored + " " + history.remaining()];
}

module.exports = { addAsset, updateAsset, deleteAsset, undoCommands };
