"use strict";

const ID_MIN = 1;
const ID_MAX = 1000000000;
const VALUE_MIN = -100000;
const VALUE_MAX = 100000;

function tokenize(line) {
    const trimmed = line.trim();
    if (trimmed.length === 0) {
        return [];
    }
    return trimmed.split(/\s+/);
}

function isIntegerToken(text) {
    if (typeof text !== "string" || text.length === 0) {
        return false;
    }
    return /^[+-]?\d+$/.test(text);
}

function parseBounded(text, low, high) {
    if (!isIntegerToken(text)) {
        return null;
    }
    const value = Number(text);
    if (!Number.isSafeInteger(value) || value < low || value > high) {
        return null;
    }
    return value;
}

function parseId(text) {
    return parseBounded(text, ID_MIN, ID_MAX);
}

function parseValue(text) {
    return parseBounded(text, VALUE_MIN, VALUE_MAX);
}

function parseK(text) {
    return parseBounded(text, 1, 1000);
}

module.exports = {
    tokenize,
    isIntegerToken,
    parseBounded,
    parseId,
    parseValue,
    parseK,
};
