"use strict";

const MAX_ID = 16;

function tokenize(line) {
    return line.trim().split(/\s+/).filter((tok) => tok.length > 0);
}

function parse_int(token) {
    if (!token) {
        return null;
    }
    let start = 0;
    if (token[0] === "-") {
        start = 1;
    }
    if (start === token.length) {
        return null;
    }
    for (let i = start; i < token.length; i += 1) {
        const ch = token[i];
        if (ch < "0" || ch > "9") {
            return null;
        }
    }
    const value = Number(token);
    if (!Number.isSafeInteger(value)) {
        return null;
    }
    if (value < -2000000000 || value > 2000000000) {
        return null;
    }
    return value;
}

function is_letter(ch) {
    return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function is_digit(ch) {
    return ch >= "0" && ch <= "9";
}

function valid_track_id(text) {
    if (text === undefined || text === null) {
        return false;
    }
    if (text.length < 1 || text.length > MAX_ID) {
        return false;
    }
    if (!is_letter(text[0])) {
        return false;
    }
    for (let i = 1; i < text.length; i += 1) {
        const ch = text[i];
        if (!is_letter(ch) && !is_digit(ch) && ch !== "_") {
            return false;
        }
    }
    return true;
}

function parse_bpm(token, low, high) {
    const value = parse_int(token);
    if (value === null || value < low || value > high) {
        return null;
    }
    return value;
}

function parse_ms(token) {
    const value = parse_int(token);
    if (value === null || value < 0) {
        return null;
    }
    return value;
}

function parse_span(t0_token, t1_token) {
    const low = parse_ms(t0_token);
    const high = parse_ms(t1_token);
    if (low === null || high === null || low > high) {
        return null;
    }
    return [low, high];
}

function parse_k(token) {
    const value = parse_int(token);
    if (value === null || value < 1 || value > 1000) {
        return null;
    }
    return value;
}

function command_of(tokens) {
    if (tokens.length === 0) {
        return null;
    }
    const head = tokens[0].toUpperCase();
    if (!/^[A-Z]+$/.test(head)) {
        return null;
    }
    return head;
}

module.exports = {
    tokenize,
    parse_int,
    valid_track_id,
    parse_bpm,
    parse_ms,
    parse_span,
    parse_k,
    command_of,
};
