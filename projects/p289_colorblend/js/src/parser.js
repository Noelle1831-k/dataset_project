"use strict";

const ID_PATTERN = /^[A-Za-z][A-Za-z0-9_-]*$/;

function fail(code) {
    const error = new Error(code);
    error.code = code;
    throw error;
}

function tokenize(line) {
    const trimmed = line.trim();
    if (trimmed.length === 0) {
        return [];
    }
    return trimmed.split(/\s+/);
}

function validId(token) {
    if (token === undefined || token === null || token.length > 31) {
        return false;
    }
    return ID_PATTERN.test(token);
}

function parseIntBounded(token, low, high) {
    if (token === undefined || token.length === 0) {
        fail("RANGE");
    }
    let text = token;
    let sign = 1;
    if (text[0] === "+" || text[0] === "-") {
        if (text[0] === "-") {
            sign = -1;
        }
        text = text.slice(1);
    }
    if (text.length === 0 || !/^\d+$/.test(text)) {
        fail("RANGE");
    }
    const value = sign * Number(text);
    if (value < low || value > high) {
        fail("RANGE");
    }
    return value;
}

function requireId(token) {
    if (!validId(token)) {
        fail("ID");
    }
    return token;
}

module.exports = { tokenize, validId, parseIntBounded, requireId, fail };
