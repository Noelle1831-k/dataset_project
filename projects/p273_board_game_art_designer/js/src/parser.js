"use strict";

const KINDS = ["board", "card", "token"];
const MAX_ID = 1000000;
const MAX_NAME = 32;

function parseInteger(text) {
    if (typeof text !== "string" || text.length === 0) {
        return null;
    }
    let start = 0;
    if (text[0] === "+" || text[0] === "-") {
        start = 1;
    }
    if (start >= text.length) {
        return null;
    }
    for (let i = start; i < text.length; i += 1) {
        const code = text.charCodeAt(i);
        if (code < 48 || code > 57) {
            return null;
        }
    }
    const value = Number(text);
    if (!Number.isSafeInteger(value) || value < -1000000000 || value > 1000000000) {
        return null;
    }
    return value;
}

function inRange(value, low, high) {
    return value !== null && value >= low && value <= high;
}

function normalizeKind(text) {
    const value = text.toLowerCase();
    for (const kind of KINDS) {
        if (kind === value) {
            return kind;
        }
    }
    return null;
}

function validName(text) {
    if (text.length === 0 || text.length > MAX_NAME) {
        return false;
    }
    for (let i = 0; i < text.length; i += 1) {
        const ch = text[i];
        const code = text.charCodeAt(i);
        const digit = code >= 48 && code <= 57;
        const letter = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
        if (!digit && !letter && ch !== "_" && ch !== "-") {
            return false;
        }
    }
    return true;
}

function fail(code) {
    return [null, "ERR " + code];
}

function parseAdd(args) {
    if (args.length !== 6) {
        return fail("SYNTAX");
    }
    const id = parseInteger(args[0]);
    if (!inRange(id, 1, MAX_ID)) {
        return fail("ID");
    }
    const kind = normalizeKind(args[1]);
    if (kind === null) {
        return fail("KIND");
    }
    if (!validName(args[2])) {
        return fail("ARG");
    }
    const palette = parseInteger(args[3]);
    const complexity = parseInteger(args[4]);
    const layer = parseInteger(args[5]);
    if (!inRange(palette, 1, 8) || !inRange(complexity, 0, 100) || !inRange(layer, 0, 5)) {
        return fail("ARG");
    }
    return [{ id, kind, name: args[2], palette, complexity, layer }, null];
}

function parseUpdate(args) {
    if (args.length !== 4) {
        return fail("SYNTAX");
    }
    const id = parseInteger(args[0]);
    if (!inRange(id, 1, MAX_ID)) {
        return fail("ID");
    }
    const palette = parseInteger(args[1]);
    const complexity = parseInteger(args[2]);
    const layer = parseInteger(args[3]);
    if (!inRange(palette, 1, 8) || !inRange(complexity, 0, 100) || !inRange(layer, 0, 5)) {
        return fail("ARG");
    }
    return [{ id, palette, complexity, layer }, null];
}

function parseQuery(args) {
    if (args.length !== 3) {
        return fail("SYNTAX");
    }
    const kind = args[0].toLowerCase() === "all" ? "all" : normalizeKind(args[0]);
    if (kind === null) {
        return fail("KIND");
    }
    const low = parseInteger(args[1]);
    const high = parseInteger(args[2]);
    if (!inRange(low, 0, 100) || !inRange(high, 0, 5)) {
        return fail("ARG");
    }
    return [{ kind, low, high }, null];
}

function parseRank(args) {
    if (args.length !== 2) {
        return fail("SYNTAX");
    }
    const kind = args[0].toLowerCase() === "all" ? "all" : normalizeKind(args[0]);
    if (kind === null) {
        return fail("KIND");
    }
    const limit = parseInteger(args[1]);
    if (!inRange(limit, 1, 128)) {
        return fail("ARG");
    }
    return [{ kind, limit }, null];
}

function parseUndo(args) {
    if (args.length !== 1) {
        return fail("SYNTAX");
    }
    const count = parseInteger(args[0]);
    if (count === null) {
        return fail("SYNTAX");
    }
    if (count <= 0) {
        return fail("ARG");
    }
    return [count, null];
}

module.exports = {
    KINDS, MAX_ID, MAX_NAME, parseInteger, inRange, normalizeKind,
    validName, parseAdd, parseUpdate, parseQuery, parseRank, parseUndo
};
