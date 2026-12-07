"use strict";

const { parseInteger } = require("./parser");

const HISTORY_LIMIT = 512;

function pushSnapshot(canvas) {
    const snapshot = {
        colors: canvas.colors.map((row) => row.slice()),
        owners: canvas.owners.map((row) => row.slice()),
    };
    if (canvas.history.length >= HISTORY_LIMIT) {
        canvas.history.shift();
    }
    canvas.history.push(snapshot);
    return canvas.history.length;
}

function restoreSnapshot(canvas, snapshot) {
    canvas.colors = snapshot.colors.map((row) => row.slice());
    canvas.owners = snapshot.owners.map((row) => row.slice());
}

function commandUndo(state, args) {
    if (!state.hasCanvas()) {
        return ["ERR NO_CANVAS"];
    }
    if (args.length > 1) {
        return ["ERR SYNTAX"];
    }
    let steps = 1;
    if (args.length === 1) {
        const parsed = parseInteger(args[0], 1, HISTORY_LIMIT);
        if (parsed.error !== null) {
            return ["ERR " + parsed.error];
        }
        steps = parsed.value;
    }
    const canvas = state.canvas;
    if (canvas.history.length === 0) {
        return ["ERR NO_HISTORY"];
    }
    const count = Math.min(steps, canvas.history.length);
    let snapshot = null;
    for (let index = 0; index < count; index += 1) {
        snapshot = canvas.history.pop();
    }
    restoreSnapshot(canvas, snapshot);
    return ["OK UNDO " + count + " " + canvas.history.length];
}

module.exports = { HISTORY_LIMIT, pushSnapshot, restoreSnapshot, commandUndo };
