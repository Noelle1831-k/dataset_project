"use strict";

const INTEGER_TEXT = /^[+-]?[0-9]+$/;
const ID_TEXT = /^[A-Za-z0-9_]{1,16}$/;

function tokenize(line) {
    const text = line.trim();
    if (text.length === 0) {
        return [];
    }
    return text.split(/\s+/);
}

function parseInteger(token, low, high) {
    if (typeof token !== "string" || !INTEGER_TEXT.test(token)) {
        return null;
    }
    const value = Number(token);
    if (!Number.isInteger(value) || value < low || value > high) {
        return null;
    }
    return value;
}

function parsePower(token) {
    return parseInteger(token, 1, 1000);
}

function validId(token) {
    return typeof token === "string" && ID_TEXT.test(token);
}

function commandName(tokens) {
    if (tokens.length === 0) {
        return "";
    }
    return tokens[0].toUpperCase();
}

function expectArgc(tokens, count) {
    return tokens.length === count;
}

module.exports = {
    tokenize,
    parseInteger,
    parsePower,
    validId,
    commandName,
    expectArgc,
};
