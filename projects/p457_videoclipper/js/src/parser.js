"use strict";

const MAX_MS = 1000000;
const MAX_CLIPS = 4096;
const MAX_HISTORY = 8192;
const MAX_NUMBER = 1000000000;

function tokenize(line) {
    const trimmed = line.trim();
    if (trimmed.length === 0) {
        return [];
    }
    return trimmed.split(/[ \t\r\n\f\v]+/);
}

function isAsciiAlnum(ch) {
    return (ch >= "a" && ch <= "z") ||
        (ch >= "A" && ch <= "Z") ||
        (ch >= "0" && ch <= "9");
}

function validToken(value, maxLength) {
    if (value.length === 0 || value.length > maxLength) {
        return false;
    }
    let index = 0;
    while (index < value.length) {
        const ch = value[index];
        if (!isAsciiAlnum(ch) && "._-:".indexOf(ch) < 0) {
            return false;
        }
        index += 1;
    }
    return true;
}

function parseIntStrict(text) {
    if (text === undefined || text === null || text.length === 0) {
        return null;
    }
    let sign = 1;
    let index = 0;
    if (text[0] === "+" || text[0] === "-") {
        if (text[0] === "-") {
            sign = -1;
        }
        index = 1;
    }
    if (index >= text.length) {
        return null;
    }
    let value = 0;
    while (index < text.length) {
        const ch = text[index];
        if (ch < "0" || ch > "9") {
            return null;
        }
        value = value * 10 + (ch.charCodeAt(0) - 48);
        if (value > MAX_NUMBER) {
            return null;
        }
        index += 1;
    }
    return sign * value;
}

function inRange(value, low, high) {
    return value !== null && value >= low && value <= high;
}

function commandName(token) {
    return token.toUpperCase();
}

module.exports = {
    MAX_MS, MAX_CLIPS, MAX_HISTORY, MAX_NUMBER,
    tokenize, validToken, parseIntStrict, inRange, commandName,
};
