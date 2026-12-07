"use strict";
const { MEDIA, SORTS } = require("./domain");
const { LexError, checkKeys, parseSlug, parseIntStrict } = require("./lexer");

const SEARCH_KEYS = new Set([
    "region", "medium", "tag", "min_score", "max_score",
    "year_from", "year_to", "sort", "limit",
]);

function compareRows(mode, left, right) {
    if (mode === "score_desc" || mode === "score_asc") {
        if (left.score !== right.score) {
            return mode === "score_desc" ? right.score - left.score : left.score - right.score;
        }
    }
    if (mode === "year_asc" && left.year !== right.year) {
        return left.year - right.year;
    }
    if (left.ident < right.ident) {
        return -1;
    }
    return left.ident > right.ident ? 1 : 0;
}

function runSearch(registry, fields) {
    try {
        checkKeys(fields, SEARCH_KEYS);
        const region = fields.region === undefined ? undefined : parseSlug(fields.region);
        const medium = fields.medium;
        if (medium !== undefined && !MEDIA.includes(medium)) {
            throw new LexError("medium");
        }
        const tag = fields.tag === undefined ? undefined : parseSlug(fields.tag, 12);
        const low = fields.min_score === undefined ? 0 : parseIntStrict(fields.min_score, 0, 10000);
        const high = fields.max_score === undefined ? 10000 : parseIntStrict(fields.max_score, 0, 10000);
        const yearLow = fields.year_from === undefined ? 1000 : parseIntStrict(fields.year_from, 1000, 2100);
        const yearHigh = fields.year_to === undefined ? 2100 : parseIntStrict(fields.year_to, 1000, 2100);
        const mode = fields.sort === undefined ? "id_asc" : fields.sort;
        if (!SORTS.includes(mode)) {
            throw new LexError("sort");
        }
        const limit = fields.limit === undefined ? 100 : parseIntStrict(fields.limit, 1, 100);
        if (low > high || yearLow > yearHigh) {
            throw new LexError("range");
        }
        const found = [];
        for (const item of registry.candidates(region, medium)) {
            if (item.score < low || item.score > high) {
                continue;
            }
            if (item.year < yearLow || item.year > yearHigh) {
                continue;
            }
            if (tag !== undefined && !item.tags.includes(tag)) {
                continue;
            }
            found.push(item);
        }
        found.sort((left, right) => compareRows(mode, left, right));
        return { ok: true, matched: found.length, rows: found.slice(0, limit) };
    } catch (error) {
        if (error instanceof LexError) {
            return { ok: false, matched: 0, rows: [] };
        }
        throw error;
    }
}

module.exports = { runSearch, SEARCH_KEYS };
