"use strict";

const MAX_LINE = 4096;
const ID_PATTERN = /^[A-Za-z0-9_]{1,16}$/;
const TERRAIN_BP = [10000, 7000, 5500, 8000];

function tokenizeLine(line) {
    if (line === null || line === undefined) {
        return [];
    }
    const text = line.trim();
    if (text.length > MAX_LINE) {
        return null;
    }
    if (text.length === 0) {
        return [];
    }
    return text.split(/\s+/);
}

function parseInteger(token) {
    if (typeof token !== "string" || token.length === 0) {
        return null;
    }
    let start = 0;
    if (token[0] === "+" || token[0] === "-") {
        start = 1;
    }
    if (start === token.length) {
        return null;
    }
    for (let index = start; index < token.length; index += 1) {
        const code = token.charCodeAt(index);
        if (code < 48 || code > 57) {
            return null;
        }
    }
    const value = Number(token);
    if (!Number.isSafeInteger(value)) {
        return null;
    }
    return value;
}

function parseRange(token, minimum, maximum) {
    const value = parseInteger(token);
    if (value === null) {
        return null;
    }
    if (value < minimum || value > maximum) {
        return null;
    }
    return value;
}

function validId(token) {
    if (typeof token !== "string") {
        return false;
    }
    return ID_PATTERN.test(token);
}

function terrainCode(progress) {
    const segment = Math.floor(progress / 100);
    return segment % 4;
}

function terrainBp(progress) {
    return TERRAIN_BP[terrainCode(progress)];
}

module.exports = {
    MAX_LINE,
    tokenizeLine,
    parseInteger,
    parseRange,
    validId,
    terrainCode,
    terrainBp,
};
