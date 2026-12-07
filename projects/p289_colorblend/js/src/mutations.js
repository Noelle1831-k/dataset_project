"use strict";

const { parseIntBounded, requireId, fail } = require("./parser");
const { Stop } = require("./store");

function addStop(store, tokens) {
    if (tokens.length !== 7) {
        fail("ARGS");
    }
    const sid = requireId(tokens[1]);
    const pos = parseIntBounded(tokens[2], 0, 1000);
    const red = parseIntBounded(tokens[3], 0, 255);
    const green = parseIntBounded(tokens[4], 0, 255);
    const blue = parseIntBounded(tokens[5], 0, 255);
    const alpha = parseIntBounded(tokens[6], 0, 255);
    if (store.find(sid) >= 0) {
        return "ERR DUP";
    }
    if (!store.add(new Stop(sid, pos, red, green, blue, alpha))) {
        return "ERR FULL";
    }
    return "OK ADD " + sid;
}

function setStop(store, tokens) {
    if (tokens.length !== 4) {
        fail("ARGS");
    }
    const sid = requireId(tokens[1]);
    const field = tokens[2];
    if (!["p", "r", "g", "b", "a"].includes(field)) {
        return "ERR FIELD";
    }
    const high = field === "p" ? 1000 : 255;
    const value = parseIntBounded(tokens[3], 0, high);
    const index = store.find(sid);
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    store.items[index].setField(field, value);
    return "OK SET " + sid + " " + field + " " + value;
}

function deleteStop(store, tokens) {
    if (tokens.length !== 2) {
        fail("ARGS");
    }
    const sid = requireId(tokens[1]);
    if (!store.remove(sid)) {
        return "ERR NOTFOUND";
    }
    return "OK DEL " + sid;
}

function applyMutation(store, tokens) {
    const command = tokens[0];
    if (command === "ADD") {
        return addStop(store, tokens);
    }
    if (command === "SET") {
        return setStop(store, tokens);
    }
    return deleteStop(store, tokens);
}

module.exports = { addStop, setStop, deleteStop, applyMutation };
