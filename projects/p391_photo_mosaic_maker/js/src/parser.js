"use strict";

const ID_PATTERN = /^[A-Za-z][A-Za-z0-9_]{0,15}$/;
const INT_PATTERN = /^[+-]?\d+$/;

function tokenize(line) {
    return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(text, low, high) {
    if (!INT_PATTERN.test(text)) {
        return { value: null, error: "BAD_INT" };
    }
    const digits = (text[0] === "+" || text[0] === "-") ? text.slice(1) : text;
    if (digits.length > 12) {
        return { value: null, error: "RANGE" };
    }
    const value = Number(text);
    if (value < low || value > high) {
        return { value: null, error: "RANGE" };
    }
    return { value, error: null };
}

function parseIdentifier(text) {
    return ID_PATTERN.test(text) ? text : null;
}

function parseStyle(text) {
    return parseInteger(text, 0, 2);
}

function parseScaledSpan(size, scale) {
    const span = Math.floor((size * scale) / 100);
    return span > 0 ? span : 1;
}

function clipInterval(start, span, limit) {
    const lo = Math.max(0, start);
    const hi = Math.min(limit - 1, start + span - 1);
    if (lo > hi) {
        return null;
    }
    return [lo, hi];
}

module.exports = {
    tokenize,
    parseInteger,
    parseIdentifier,
    parseStyle,
    parseScaledSpan,
    clipInterval,
};
