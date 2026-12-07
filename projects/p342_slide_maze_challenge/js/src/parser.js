"use strict";

const ALPHABET = "._#PE*T";

function splitLine(line) {
    const text = line.trim();
    if (!text) {
        return [];
    }
    return text.split(/\s+/);
}

function parse_int(token, low, high) {
    if (!token || token.length > 9 || !/^[0-9]+$/.test(token)) {
        return null;
    }
    const value = parseInt(token, 10);
    if (value < low || value > high) {
        return null;
    }
    return value;
}

function valid_id(token) {
    if (!token || token.length > 32) {
        return false;
    }
    return /^[A-Za-z0-9_-]+$/.test(token);
}

function parse_dir(token) {
    if (token.length !== 1) {
        return null;
    }
    return "UDLR".includes(token) ? token : null;
}

function parse_init(tokens) {
    if (tokens.length < 2 || !valid_id(tokens[1])) {
        return null;
    }
    if (tokens.length < 4) {
        return null;
    }
    const rows = parse_int(tokens[2], 1, 50);
    const cols = parse_int(tokens[3], 1, 50);
    if (rows === null || cols === null || rows * cols > 2500) {
        return null;
    }
    if (tokens.length !== 4 + rows) {
        return null;
    }
    const cells = tokens.slice(4);
    for (const row of cells) {
        if (row.length !== cols) {
            return null;
        }
        for (const ch of row) {
            if (!ALPHABET.includes(ch)) {
                return null;
            }
        }
    }
    return { id: tokens[1], rows: rows, cols: cols, cells: cells };
}

module.exports = { splitLine, parse_int, valid_id, parse_dir, parse_init };
