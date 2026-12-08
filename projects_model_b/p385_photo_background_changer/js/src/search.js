"use strict";
// Predicate filtering, stable multi-key ordering, and top-K selection.
const { BG_STYLES, STATES } = require("./domain");
const {
  ProtocolError, checkKeys, decodeEnum, decodeInt,
} = require("./lexer");

const SORTS = ["score", "id", "mask_px"];
const ORDERS = ["asc", "desc"];

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function filterPhotos(photos, pairs) {
  checkKeys(pairs, [
    "bg_style", "state", "min_score", "max_score", "sort", "order", "limit",
  ]);
  const minScore = decodeInt(
    pairs.min_score === undefined ? "0" : pairs.min_score, 0, 10000);
  const maxScore = decodeInt(
    pairs.max_score === undefined ? "10000" : pairs.max_score, 0, 10000);
  if (minScore > maxScore) throw new ProtocolError("RANGE");
  const style = pairs.bg_style === undefined
    ? null : decodeEnum(pairs.bg_style, BG_STYLES);
  const state = pairs.state === undefined
    ? null : decodeEnum(pairs.state, STATES);
  const sortKey = decodeEnum(pairs.sort === undefined ? "id" : pairs.sort,
    SORTS);
  const order = decodeEnum(pairs.order === undefined ? "asc" : pairs.order,
    ORDERS);
  const limit = decodeInt(pairs.limit === undefined ? "100" : pairs.limit,
    0, 100);
  const matches = photos.filter((photo) => (
    (style === null || photo.bg_style === style)
    && (state === null || photo.state === state)
    && photo.score >= minScore && photo.score <= maxScore
  ));
  matches.sort((left, right) => {
    if (sortKey === "id") {
      const cmp = compareIds(left.photo_id, right.photo_id);
      return order === "desc" ? -cmp : cmp;
    }
    const lv = sortKey === "score" ? left.score : left.mask_px;
    const rv = sortKey === "score" ? right.score : right.mask_px;
    if (lv !== rv) return order === "desc" ? rv - lv : lv - rv;
    return compareIds(left.photo_id, right.photo_id);
  });
  return { count: matches.length, rows: matches.slice(0, limit) };
}

function rowLine(photo) {
  return `ROW id=${photo.photo_id} state=${photo.state} `
    + `bg_style=${photo.bg_style} score=${photo.score} mask_px=${photo.mask_px}`;
}

module.exports = { filterPhotos, rowLine, compareIds };
