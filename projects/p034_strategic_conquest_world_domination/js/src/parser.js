"use strict";

const OWNERS = ["P1", "A1", "A2"];
const INT_LIMIT = 1000000000;

function tokenize(line) {
    return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseInteger(text) {
    if (text === undefined || text === null || text === "") {
        return null;
    }
    if (!/^[+-]?[0-9]+$/.test(text)) {
        return null;
    }
    const value = Number(text);
    if (!Number.isInteger(value) || Math.abs(value) > INT_LIMIT) {
        return null;
    }
    return value;
}

function argCount(tokens, expected) {
    return tokens.length === expected;
}

function ownerExists(name) {
    return OWNERS.includes(name);
}

function validLimit(text, low, high) {
    const value = parseInteger(text);
    if (value === null || value < low || value > high) {
        return null;
    }
    return value;
}

function csvIds(values) {
    return values.map((value) => String(value)).join(",");
}

module.exports = { OWNERS, tokenize, parseInteger, argCount, ownerExists, validLimit, csvIds };
