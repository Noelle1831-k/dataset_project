"use strict";

class LexError extends Error {
    constructor(code) {
        super(code);
        this.code = code;
    }
}

function lexLine(line) {
    const text = line.trim();
    if (!text) throw new LexError("SYNTAX");
    const parts = text.split(/\s+/);
    const command = parts[0].toUpperCase();
    if (!/^[A-Z]+$/.test(command)) throw new LexError("SYNTAX");
    return { command, fields: parts.slice(1) };
}

function parsePairs(fields) {
    const result = {};
    for (const field of fields) {
        const pieces = field.split("=");
        if (pieces.length !== 2 || !pieces[0] || !pieces[1]) {
            throw new LexError("SYNTAX");
        }
        const key = pieces[0].toLowerCase();
        if (Object.prototype.hasOwnProperty.call(result, key)) {
            throw new LexError("SYNTAX");
        }
        result[key] = pieces[1];
    }
    return result;
}

function decodeInt(text, low, high) {
    if (typeof text !== "string" || !text) throw new LexError("BAD_ARG");
    const body = text[0] === "+" || text[0] === "-" ? text.slice(1) : text;
    if (!body || !/^[0-9]+$/.test(body)) throw new LexError("BAD_ARG");
    const value = Number(text);
    if (!Number.isSafeInteger(value) || value < low || value > high) {
        throw new LexError("BAD_ARG");
    }
    return value;
}

function decodeId(text) {
    if (typeof text !== "string" || text.length < 1 || text.length > 16) {
        throw new LexError("BAD_ARG");
    }
    if (!/^[A-Za-z0-9_-]+$/.test(text)) throw new LexError("BAD_ARG");
    return text;
}

function decodeValues(text) {
    const chunks = text.split(",");
    if (chunks.length < 1 || chunks.length > 32) throw new LexError("BAD_ARG");
    const values = [];
    for (const chunk of chunks) values.push(decodeInt(chunk, 0, 1000000));
    return values;
}

module.exports = { LexError, lexLine, parsePairs, decodeInt, decodeId, decodeValues };
