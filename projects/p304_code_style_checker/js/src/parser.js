const LANGS = ["py", "js", "cpp", "c"];
const ID_PATTERN = /^[A-Za-z0-9_-]{1,32}$/;
const INT_PATTERN = /^[+-]?\d+$/;

function tokenize(line) {
    const stripped = line.trim();
    if (stripped.length === 0) {
        return [];
    }
    return stripped.split(/\s+/);
}

function parseStrictInt(text, low, high) {
    if (typeof text !== "string" || !INT_PATTERN.test(text)) {
        return null;
    }
    const value = Number(text);
    if (!Number.isSafeInteger(value)) {
        return null;
    }
    if (value < low || value > high) {
        return null;
    }
    return value;
}

function validId(text) {
    return typeof text === "string" && ID_PATTERN.test(text);
}

function parseLang(text) {
    if (typeof text !== "string") {
        return null;
    }
    const lower = text.toLowerCase();
    return LANGS.includes(lower) ? lower : null;
}

function parseLangFilter(text) {
    if (text === "*") {
        return "*";
    }
    return parseLang(text);
}

function parseTail(args, count) {
    if (args.length !== count) {
        return null;
    }
    return args;
}

module.exports = { LANGS, tokenize, parseStrictInt, validId, parseLang, parseLangFilter, parseTail };
