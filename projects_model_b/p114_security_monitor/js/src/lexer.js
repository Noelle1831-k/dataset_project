function lexError(code) {
    const error = new Error(code);
    error.code = code;
    return error;
}

function tokenize(line) {
    return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parsePairs(tokens) {
    const pairs = {};
    for (const token of tokens) {
        const pieces = token.split("=");
        if (pieces.length !== 2 || pieces[0].length === 0 || pieces[1].length === 0) {
            throw lexError("SYNTAX");
        }
        if (Object.prototype.hasOwnProperty.call(pairs, pieces[0])) {
            throw lexError("SYNTAX");
        }
        pairs[pieces[0]] = pieces[1];
    }
    return pairs;
}

function parseIntStrict(raw) {
    if (typeof raw !== "string" || !/^[+-]?\d+$/.test(raw)) {
        throw lexError("BAD_VALUE");
    }
    const value = Number(raw);
    if (!Number.isSafeInteger(value) || value < -1000000000 || value > 1000000000) {
        throw lexError("BAD_VALUE");
    }
    return value;
}

function boundedInt(raw, label, low, high) {
    const value = parseIntStrict(raw);
    if (value < low || value > high) {
        throw lexError("BAD_VALUE");
    }
    return value;
}

function requireKeys(pairs, allowed, required) {
    const keys = Object.keys(pairs);
    if (keys.some((key) => !allowed.includes(key))) {
        throw lexError("BAD_ARG");
    }
    if (required.some((key) => !Object.prototype.hasOwnProperty.call(pairs, key))) {
        throw lexError("BAD_ARG");
    }
}

module.exports = { lexError, tokenize, parsePairs, parseIntStrict, boundedInt, requireKeys };
