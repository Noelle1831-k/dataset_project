"use strict";

const { findUser } = require("./store");

function recordAddEx(eid) {
    return { kind: "EX", key: eid };
}

function recordDelEx(exercise) {
    return { kind: "DEL", key: exercise.eid, ex: exercise.copy() };
}

function recordProfile(uid, user) {
    if (user === null) {
        return { kind: "USR", key: uid, prev: null };
    }
    const prev = { goal: user.goal, level: user.level,
        equipMask: user.equipMask, maxDuration: user.maxDuration };
    return { kind: "USR", key: uid, prev: prev };
}

function recordLog(uid, exId, minutes, calories) {
    return { kind: "LOG", key: uid, exId: exId, minutes: minutes, calories: calories };
}

function revert(state, entry) {
    const key = entry.key;
    if (entry.kind === "EX") {
        delete state.exercises[key];
        return "OK UNDO EX " + key;
    }
    if (entry.kind === "DEL") {
        state.exercises[key] = entry.ex;
        return "OK UNDO DEL " + key;
    }
    if (entry.kind === "USR") {
        const user = findUser(state, key);
        if (user === undefined) {
            return "OK UNDO USR " + key;
        }
        const prev = entry.prev;
        if (prev === null) {
            delete state.users[key];
        } else {
            user.goal = prev.goal;
            user.level = prev.level;
            user.equipMask = prev.equipMask;
            user.maxDuration = prev.maxDuration;
        }
        return "OK UNDO USR " + key;
    }
    const user = findUser(state, key);
    if (user === undefined || user.sessions.length === 0) {
        return "OK UNDO LOG " + key;
    }
    const session = user.sessions.pop();
    user.totalMin -= session.minutes;
    user.totalCal -= session.calories;
    return "OK UNDO LOG " + key;
}

function cmdUndo(state, args) {
    if (args.length !== 1) {
        return ["ERR ARG"];
    }
    if (state.undo.length === 0) {
        return ["ERR EMPTY"];
    }
    return [revert(state, state.undo.pop())];
}

module.exports = { recordAddEx, recordDelEx, recordProfile, recordLog, revert, cmdUndo };
