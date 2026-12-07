"use strict";

// Create, update and delete state transitions with full validation.

const parser = require("./parser");
const storeModule = require("./store");

function checkFields(raw, selfId) {
    if (raw.length !== 5) {
        return null;
    }
    const dur = parser.parseUint(raw[1]);
    const prio = parser.parseUint(raw[2]);
    const deadline = parser.parseUint(raw[3]);
    if (!parser.inRange(dur, 1, parser.MAX_DUR)) {
        return null;
    }
    if (!parser.inRange(prio, 1, 100)) {
        return null;
    }
    if (!parser.inRange(deadline, 0, parser.MAX_DEADLINE)) {
        return null;
    }
    const deps = parser.parseDeps(raw[4], selfId);
    if (deps === null) {
        return null;
    }
    return { dur: dur, prio: prio, deadline: deadline, deps: deps };
}

function checkDeps(store, deps) {
    for (let i = 0; i < deps.length; i += 1) {
        if (!store.has(deps[i])) {
            return "ERR DEP";
        }
    }
    return null;
}

function addTask(store, history, raw) {
    if (raw.length !== 5) {
        return "ERR SYNTAX";
    }
    const id = parser.parseUint(raw[0]);
    if (!parser.inRange(id, 1, parser.MAX_ID)) {
        return "ERR ARG";
    }
    const fields = checkFields(raw, id);
    if (fields === null) {
        return "ERR ARG";
    }
    const bad = checkDeps(store, fields.deps);
    if (bad !== null) {
        return bad;
    }
    if (store.has(id)) {
        return "ERR DUP";
    }
    if (store.count() >= storeModule.MAX_TASKS) {
        return "ERR CAP";
    }
    history.record(store);
    store.insert(storeModule.makeTask(id, fields.dur, fields.prio, fields.deadline, fields.deps));
    return "OK ADD " + String(id);
}

function updateTask(store, history, raw) {
    if (raw.length !== 5) {
        return "ERR SYNTAX";
    }
    const id = parser.parseUint(raw[0]);
    if (!parser.inRange(id, 1, parser.MAX_ID)) {
        return "ERR ARG";
    }
    if (!store.has(id)) {
        return "ERR NOTFOUND";
    }
    const fields = checkFields(raw, id);
    if (fields === null) {
        return "ERR ARG";
    }
    const bad = checkDeps(store, fields.deps);
    if (bad !== null) {
        return bad;
    }
    history.record(store);
    store.replace(storeModule.makeTask(id, fields.dur, fields.prio, fields.deadline, fields.deps));
    return "OK UPD " + String(id);
}

function deleteTask(store, history, raw) {
    if (raw.length !== 1) {
        return "ERR SYNTAX";
    }
    const id = parser.parseUint(raw[0]);
    if (!parser.inRange(id, 1, parser.MAX_ID)) {
        return "ERR ARG";
    }
    if (!store.has(id)) {
        return "ERR NOTFOUND";
    }
    history.record(store);
    store.remove(id);
    return "OK DEL " + String(id);
}

module.exports = { addTask: addTask, updateTask: updateTask, deleteTask: deleteTask };
