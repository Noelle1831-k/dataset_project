"use strict";

// Line tokenizer and strict unsigned-integer argument parsing.

const MAX_ID = 999999;
const MAX_DUR = 100000;
const MAX_DEADLINE = 1000000;
const MAX_DEPS = 32;
const MAX_TOKENS = 16;

function tokenize(line) {
    const tokens = [];
    const pieces = line.trim().split(/\s+/);
    for (let i = 0; i < pieces.length; i += 1) {
        if (tokens.length >= MAX_TOKENS) {
            break;
        }
        if (pieces[i] !== "") {
            tokens.push(pieces[i]);
        }
    }
    return tokens;
}

function parseUint(text) {
    if (typeof text !== "string" || text === "") {
        return null;
    }
    if (text.length > 9) {
        return null;
    }
    for (let i = 0; i < text.length; i += 1) {
        const code = text.charCodeAt(i);
        if (code < 48 || code > 57) {
            return null;
        }
    }
    return parseInt(text, 10);
}

function inRange(value, low, high) {
    if (value === null || value === undefined) {
        return false;
    }
    return value >= low && value <= high;
}

function parseDeps(text, selfId) {
    if (text === "-") {
        return [];
    }
    if (text === "") {
        return null;
    }
    const seen = [];
    const pieces = text.split(",");
    for (let i = 0; i < pieces.length; i += 1) {
        const piece = pieces[i];
        if (piece === "") {
            return null;
        }
        const dep = parseUint(piece);
        if (dep === null || !inRange(dep, 1, MAX_ID)) {
            return null;
        }
        if (dep === selfId) {
            return null;
        }
        if (seen.indexOf(dep) >= 0) {
            return null;
        }
        seen.push(dep);
        if (seen.length > MAX_DEPS) {
            return null;
        }
    }
    return seen;
}

function formatDeps(deps) {
    if (deps.length === 0) {
        return "-";
    }
    return deps.join(",");
}

module.exports = {
    MAX_ID: MAX_ID,
    MAX_DUR: MAX_DUR,
    MAX_DEADLINE: MAX_DEADLINE,
    MAX_DEPS: MAX_DEPS,
    tokenize: tokenize,
    parseUint: parseUint,
    inRange: inRange,
    parseDeps: parseDeps,
    formatDeps: formatDeps,
};
