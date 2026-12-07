"use strict";

const STATUS_VALUES = ["FREE", "MODERATE", "HEAVY", "SEVERE"];

function splitTokens(line) {
    const text = line.trim();
    if (text.length === 0) {
        return [];
    }
    return text.split(/\s+/);
}

function parseIntStrict(token) {
    if (token === undefined || token.length === 0) {
        return null;
    }
    let body = token;
    if (token[0] === "-") {
        body = token.slice(1);
    }
    if (body.length === 0) {
        return null;
    }
    for (let i = 0; i < body.length; i += 1) {
        const code = body.charCodeAt(i);
        if (code < 48 || code > 57) {
            return null;
        }
    }
    const value = Number(token);
    return Number.isFinite(value) ? value : null;
}

function validId(token) {
    if (token.length < 1 || token.length > 16) {
        return false;
    }
    for (let i = 0; i < token.length; i += 1) {
        const ch = token[i];
        const good = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z")
            || (ch >= "0" && ch <= "9") || ch === "_" || ch === "-";
        if (!good) {
            return false;
        }
    }
    return true;
}

function validName(token) {
    if (token.length < 1 || token.length > 32) {
        return false;
    }
    for (let i = 0; i < token.length; i += 1) {
        const ch = token[i];
        const good = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z")
            || (ch >= "0" && ch <= "9") || ch === "_"
            || ch === "-" || ch === ".";
        if (!good) {
            return false;
        }
    }
    return true;
}

function validStatus(token) {
    return STATUS_VALUES.indexOf(token) >= 0;
}

function intField(token, low, high) {
    const value = parseIntStrict(token);
    if (value === null) {
        return { value: 0, error: "ERR SYNTAX" };
    }
    if (value < low || value > high) {
        return { value: 0, error: "ERR RANGE" };
    }
    return { value, error: null };
}

module.exports = {
    STATUS_VALUES,
    splitTokens,
    parseIntStrict,
    validId,
    validName,
    validStatus,
    intField,
};
