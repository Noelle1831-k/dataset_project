"use strict";

const RESERVED_IDS = new Set(["ALL", "TOP"]);

function tokenize(line) {
    const trimmed = line.trim();
    if (trimmed === "") {
        return [];
    }
    return trimmed.split(/\s+/);
}

function isMemberId(text) {
    if (text.length < 1 || text.length > 16) {
        return false;
    }
    if (RESERVED_IDS.has(text)) {
        return false;
    }
    return /^[A-Za-z0-9_]+$/.test(text);
}

function isEventId(text) {
    if (text.length < 1 || text.length > 12) {
        return false;
    }
    return /^[A-Za-z0-9_]+$/.test(text);
}

function isPersonName(text) {
    if (text.length < 1 || text.length > 16) {
        return false;
    }
    return /^[A-Za-z][A-Za-z0-9_-]*$/.test(text);
}

function parseInteger(text) {
    if (typeof text !== "string" || text.length === 0) {
        return null;
    }
    let body = text;
    if (body[0] === "+" || body[0] === "-") {
        body = body.slice(1);
    }
    if (body.length === 0 || body.length > 9) {
        return null;
    }
    if (!/^[0-9]+$/.test(body)) {
        return null;
    }
    const value = Number(text);
    return Number.isSafeInteger(value) ? value : null;
}

function requireCount(parts, count) {
    return parts.length === count;
}

module.exports = {
    tokenize,
    isMemberId,
    isEventId,
    isPersonName,
    parseInteger,
    requireCount,
};
