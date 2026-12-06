"use strict";

const MUSCLES = ["chest", "back", "legs", "arms", "core", "cardio"];
const EQUIPS = ["none", "dumbbell", "barbell", "machine", "band"];
const GOALS = ["strength", "endurance", "weightloss"];

function tokenize(line) {
    const parts = line.trim().split(/\s+/);
    const tokens = [];
    for (let i = 0; i < parts.length; i += 1) {
        if (parts[i].length > 0) {
            tokens.push(parts[i]);
        }
    }
    return tokens;
}

function isWord(text) {
    if (!text) {
        return false;
    }
    return /^[A-Za-z0-9_]+$/.test(text);
}

function parseInteger(text, low, high) {
    if (!text) {
        return null;
    }
    const body = text[0] === "+" || text[0] === "-" ? text.slice(1) : text;
    if (body.length === 0 || !/^[0-9]+$/.test(body)) {
        return null;
    }
    const value = Number(text);
    if (!Number.isSafeInteger(value)) {
        return null;
    }
    if (value < low || value > high) {
        return null;
    }
    return value;
}

function equipIndex(name) {
    return EQUIPS.indexOf(name);
}

function parseEquipList(text) {
    if (text === "-") {
        return 0;
    }
    let mask = 0;
    const parts = text.split(",");
    for (let i = 0; i < parts.length; i += 1) {
        const slot = equipIndex(parts[i]);
        if (parts[i].length === 0 || slot < 0) {
            return null;
        }
        mask |= 1 << slot;
    }
    return mask;
}

function muscleRank(name) {
    const slot = MUSCLES.indexOf(name);
    return slot < 0 ? MUSCLES.length : slot;
}

module.exports = { MUSCLES, EQUIPS, GOALS, tokenize, isWord, parseInteger,
    equipIndex, parseEquipList, muscleRank };
