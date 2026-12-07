"use strict";

const COMMANDS = new Set(["REGISTER", "RUN", "UPDATE", "REMOVE", "FILTER", "ROLLBACK", "REPORT", "EXIT", "QUIT"]);
const FIELD_NAMES = ["physics", "chemistry", "biology", "astronomy", "geology"];
const STATUS_NAMES = ["OPEN", "ACTIVE", "VERIFIED", "REMOVED"];

function tokenize(line) {
    return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function validId(token) {
    if (!token || token.length > 24) return false;
    if (!/^[A-Za-z]/.test(token[0])) return false;
    for (let index = 1; index < token.length; index += 1) {
        const ch = token[index];
        if (!/[A-Za-z0-9_]/.test(ch)) return false;
    }
    return true;
}

function parseInteger(token, low, high) {
    if (!token || !/^-?[0-9]+$/.test(token)) return null;
    const value = Number(token);
    if (!Number.isSafeInteger(value) || value < low || value > high) return null;
    return value;
}

function parsePairs(tokens, allowed) {
    const values = {};
    for (let index = 0; index < tokens.length; index += 1) {
        const token = tokens[index];
        const split = token.split("=");
        if (split.length !== 2 || !allowed.includes(split[0]) || !split[1]) {
            return { ok: false, values: {} };
        }
        if (Object.prototype.hasOwnProperty.call(values, split[0])) {
            return { ok: false, values: {} };
        }
        values[split[0]] = split[1];
    }
    return { ok: true, values };
}

module.exports = { COMMANDS, FIELD_NAMES, STATUS_NAMES, tokenize, validId, parseInteger, parsePairs };
