"use strict";

class LexError extends Error {
    constructor(code) {
        super(code);
        this.code = code;
    }
}

function tokenize(line) {
    const parts = line.trim().split(/\s+/);
    const command = parts[0].toUpperCase();
    const pairs = Object.create(null);
    for (const item of parts.slice(1)) {
        const cut = item.indexOf("=");
        if (cut < 0) throw new LexError("SYNTAX");
        const key = item.slice(0, cut).toLowerCase();
        const raw = item.slice(cut + 1);
        if (!key || !raw || key in pairs) throw new LexError("ARG");
        pairs[key] = raw;
    }
    return { command, pairs };
}

function ensureAllowed(pairs, allowed) {
    for (const key of Object.keys(pairs)) {
        if (!allowed.has(key)) throw new LexError("ARG");
    }
}

function toInt(raw) {
    if (!/^-?\d+$/.test(raw)) throw new LexError("ARG");
    return Number.parseInt(raw, 10);
}

function getInt(pairs, key, fallback = null) {
    if (!(key in pairs)) {
        if (fallback === null) throw new LexError("ARG");
        return fallback;
    }
    return toInt(pairs[key]);
}

function getRequired(pairs, key) {
    if (!(key in pairs)) throw new LexError("ARG");
    return toInt(pairs[key]);
}

function inRange(value, low, high, code = "BOUNDS") {
    if (value < low || value > high) throw new LexError(code);
    return value;
}

function noArgs(pairs) {
    if (Object.keys(pairs).length > 0) throw new LexError("ARG");
}

module.exports = { LexError, tokenize, ensureAllowed, toInt, getInt, getRequired, inRange, noArgs };
