"use strict";

class LexError extends Error {
    constructor(message) {
        super(message);
        this.name = "LexError";
    }
}

function parseLine(line) {
    const stripped = line.trim();
    if (stripped === "") {
        return { command: "", fields: {} };
    }
    const parts = stripped.split(/\s+/);
    const command = parts[0].toUpperCase();
    const fields = {};
    for (let index = 1; index < parts.length; index += 1) {
        const token = parts[index];
        const split = token.indexOf("=");
        if (split <= 0 || split === token.length - 1) {
            throw new LexError("expected key=value");
        }
        const key = token.slice(0, split);
        const value = token.slice(split + 1);
        if (Object.prototype.hasOwnProperty.call(fields, key)) {
            throw new LexError("duplicate field");
        }
        fields[key] = value;
    }
    return { command, fields };
}

function checkKeys(fields, allowed) {
    for (const key of Object.keys(fields)) {
        if (!allowed.has(key)) {
            throw new LexError("unknown field");
        }
    }
}

function parseSlug(text, width = 16) {
    if (typeof text !== "string" || text.length < 1 || text.length > width) {
        throw new LexError("slug width");
    }
    for (const char of text) {
        const code = char.charCodeAt(0);
        const digit = code >= 48 && code <= 57;
        const upper = code >= 65 && code <= 90;
        const lower = code >= 97 && code <= 122;
        if (!(digit || upper || lower || char === "_" || char === "-")) {
            throw new LexError("slug character");
        }
    }
    return text;
}

function parseIntStrict(text, minimum, maximum) {
    if (typeof text !== "string" || text.startsWith("+")) {
        throw new LexError("integer syntax");
    }
    const body = text.startsWith("-") ? text.slice(1) : text;
    if (body === "" || !/^[0-9]+$/.test(body)) {
        throw new LexError("integer syntax");
    }
    const value = Number(text);
    if (!Number.isSafeInteger(value)) {
        throw new LexError("integer range");
    }
    if (minimum !== undefined && value < minimum) {
        throw new LexError("integer low");
    }
    if (maximum !== undefined && value > maximum) {
        throw new LexError("integer high");
    }
    return value;
}

function parseTags(text) {
    if (text === "-") {
        return [];
    }
    const parts = text.split(",");
    if (parts.length < 1 || parts.length > 4) {
        throw new LexError("tag count");
    }
    const result = [];
    for (const part of parts) {
        const tag = parseSlug(part, 12);
        if (tag === "-" || result.includes(tag)) {
            throw new LexError("tag duplicate");
        }
        result.push(tag);
    }
    return result;
}

module.exports = {
    LexError,
    parseLine,
    checkKeys,
    parseSlug,
    parseIntStrict,
    parseTags,
};
