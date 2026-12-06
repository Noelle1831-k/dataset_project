"use strict";

class ParseError extends Error {
    constructor(code) {
        super(code);
        this.code = code;
    }
}

function tokenize(line) {
    const text = line.trim();
    if (text.length === 0) {
        return [];
    }
    return text.split(/\s+/);
}

function parseInteger(text) {
    if (!/^-?\d+/.test(text)) {
        throw new ParseError("ARG");
    }
    const value = Number.parseInt(text, 10);
    if (!Number.isSafeInteger(value)) {
        throw new ParseError("ARG");
    }
    return value;
}

function parseBounded(text, low, high) {
    const value = parseInteger(text);
    if (value < low || value > high) {
        throw new ParseError("ARG");
    }
    return value;
}

function parsePositive(text, high) {
    if (high === undefined) {
        high = 1000000000;
    }
    return parseBounded(text, 1, high);
}

function requireCount(tokens, expected) {
    if (tokens.length !== expected) {
        throw new ParseError("SYNTAX");
    }
}

function validName(name) {
    return /^[A-Za-z0-9_]{1,20}$/.test(name);
}

function parseRacerId(text) {
    return parsePositive(text, 1000000);
}

module.exports = {
    ParseError,
    tokenize,
    parseInteger,
    parseBounded,
    parsePositive,
    requireCount,
    validName,
    parseRacerId
};
