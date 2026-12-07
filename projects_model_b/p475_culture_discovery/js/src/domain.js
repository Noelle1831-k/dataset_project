"use strict";
const { LexError, checkKeys, parseIntStrict, parseSlug, parseTags } = require("./lexer");

const MEDIA = ["food", "fashion", "tradition", "music"];
const SORTS = ["score_desc", "score_asc", "year_asc", "id_asc"];
const LANDMARK_THRESHOLD = 9000;
const FEATURED_THRESHOLD = 7000;

const REGISTER_KEYS = new Set(["id", "region", "medium", "title", "score", "year", "tags"]);
const REGISTER_REQUIRED = ["id", "region", "medium", "title", "score", "year"];
const UPDATE_KEYS = new Set(["id", "region", "medium", "title", "score", "year", "tags"]);

function cloneItem(item) {
    return {
        ident: item.ident,
        region: item.region,
        medium: item.medium,
        title: item.title,
        score: item.score,
        year: item.year,
        tags: item.tags.slice(),
    };
}

function tagText(item) {
    return item.tags.length > 0 ? item.tags.join(",") : "-";
}

function itemLine(item) {
    return `ITEM id=${item.ident} region=${item.region} medium=${item.medium} title=${item.title} ` +
        `score=${item.score} year=${item.year} tags=${tagText(item)}`;
}

function buildItem(fields) {
    checkKeys(fields, REGISTER_KEYS);
    for (const key of REGISTER_REQUIRED) {
        if (!Object.prototype.hasOwnProperty.call(fields, key)) {
            throw new LexError("missing field");
        }
    }
    if (!MEDIA.includes(fields.medium)) {
        throw new LexError("medium");
    }
    return {
        ident: parseSlug(fields.id),
        region: parseSlug(fields.region),
        medium: fields.medium,
        title: parseSlug(fields.title, 32),
        score: parseIntStrict(fields.score, 0, 10000),
        year: parseIntStrict(fields.year, 1000, 2100),
        tags: parseTags(fields.tags === undefined ? "-" : fields.tags),
    };
}

function reviseItem(item, fields) {
    checkKeys(fields, UPDATE_KEYS);
    const changed = Object.keys(fields).filter((key) => key !== "id");
    if (changed.length === 0) {
        throw new LexError("empty update");
    }
    if (!Object.prototype.hasOwnProperty.call(fields, "id")) {
        throw new LexError("missing id");
    }
    const ident = parseSlug(fields.id);
    if (ident !== item.ident) {
        throw new LexError("identity mismatch");
    }
    const region = fields.region === undefined ? item.region : parseSlug(fields.region);
    const medium = fields.medium === undefined ? item.medium : fields.medium;
    if (!MEDIA.includes(medium)) {
        throw new LexError("medium");
    }
    const title = fields.title === undefined ? item.title : parseSlug(fields.title, 32);
    const score = fields.score === undefined ? item.score : parseIntStrict(fields.score, 0, 10000);
    const year = fields.year === undefined ? item.year : parseIntStrict(fields.year, 1000, 2100);
    const tags = fields.tags === undefined ? item.tags.slice() : parseTags(fields.tags);
    return { ident, region, medium, title, score, year, tags };
}

module.exports = {
    MEDIA,
    SORTS,
    LANDMARK_THRESHOLD,
    FEATURED_THRESHOLD,
    cloneItem,
    buildItem,
    reviseItem,
    itemLine,
    tagText,
};
