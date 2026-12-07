"use strict";

const store = require("./store");
const MAX_HISTORY = 40;

function newHistory() {
    return { states: [] };
}

function historyClear(history) {
    history.states = [];
}

function historyPush(history, game) {
    if (history.states.length >= MAX_HISTORY) {
        history.states.shift();
    }
    history.states.push(store.cloneGame(game));
}

function historyUndo(history) {
    if (history.states.length === 0) {
        return null;
    }
    return history.states.pop();
}

function historyDiscard(history) {
    if (history.states.length === 0) {
        return false;
    }
    history.states.pop();
    return true;
}

function historySize(history) {
    return history.states.length;
}

module.exports = { newHistory, historyClear, historyPush, historyUndo, historyDiscard, historySize };
