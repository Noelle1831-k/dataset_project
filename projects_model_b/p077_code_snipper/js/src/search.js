"use strict";

const { MAX_LINES, TAG_MAX, validateLang } = require("./domain");
const { CliError, getInt, rejectUnknown } = require("./lexer");

const SORT_FIELDS = ["quality", "lines", "id", "title"];

function validateTag(raw) {
  if (raw.length === 0 || raw.length > TAG_MAX || !/^[A-Za-z0-9_-]+$/.test(raw)) {
    throw new CliError("BAD_TAGS");
  }
  return raw;
}

function parseFilter(fields) {
  rejectUnknown(fields, ["lang", "tag", "min_quality", "max_lines", "sort", "order", "limit"]);
  const lang = fields.lang !== undefined ? validateLang(fields.lang) : null;
  const tag = fields.tag !== undefined ? validateTag(fields.tag) : null;
  const minQuality = getInt(fields, "min_quality", 0, 100, 0);
  const maxLines = getInt(fields, "max_lines", 0, MAX_LINES, MAX_LINES);
  const sort = fields.sort !== undefined ? fields.sort : "quality";
  if (!SORT_FIELDS.includes(sort)) throw new CliError("BAD_ARG");
  const order = fields.order !== undefined ? fields.order : "desc";
  if (order !== "asc" && order !== "desc") throw new CliError("BAD_ARG");
  const limit = getInt(fields, "limit", 0, 10000, -1);
  return { lang, tag, minQuality, maxLines, sort, order, limit };
}

function applyFilter(items, query) {
  const chosen = items.filter((snippet) => {
    if (query.lang !== null && snippet.lang !== query.lang) return false;
    if (query.tag !== null && !snippet.tags.split(",").includes(query.tag)) return false;
    if (snippet.quality < query.minQuality) return false;
    if (snippet.lines > query.maxLines) return false;
    return true;
  });
  chosen.sort((left, right) => left.ident - right.ident);
  const attribute = query.sort === "id" ? "ident" : query.sort;
  const direction = query.order === "desc" ? -1 : 1;
  chosen.sort((left, right) => {
    const a = left[attribute];
    const b = right[attribute];
    let cmp = 0;
    if (typeof a === "number") cmp = a - b;
    else if (a < b) cmp = -1;
    else if (a > b) cmp = 1;
    return cmp * direction;
  });
  const rows = query.limit < 0 ? chosen : chosen.slice(0, query.limit);
  return { total: chosen.length, rows };
}

function filterItems(items, fields) {
  return applyFilter(items, parseFilter(fields));
}

function leaderboard(items, fields) {
  rejectUnknown(fields, ["lang", "limit"]);
  let lang = null;
  if (fields.lang !== undefined && fields.lang !== "*") lang = validateLang(fields.lang);
  const limit = getInt(fields, "limit", 0, 10000, 5);
  const pool = items.filter((item) => lang === null || item.lang === lang);
  pool.sort((left, right) => {
    if (left.quality !== right.quality) return right.quality - left.quality;
    if (left.lines !== right.lines) return right.lines - left.lines;
    return left.ident - right.ident;
  });
  return { total: pool.length, rows: pool.slice(0, limit) };
}

module.exports = { parseFilter, applyFilter, filterItems, leaderboard, validateTag };
