"use strict";

const { checkRating, decodeStyle } = require("./domain");
const { createLexError } = require("./lexer");

const MAX_TOP_K = 100;

function collectPredicates(fields) {
  // Normalize FILTER predicates into a single lookup object.
  const preds = { empty: false };
  if (fields.category !== undefined) {
    preds.category = fields.category === "-" ? "" : fields.category;
  }
  if (fields.style !== undefined) {
    preds.style = decodeStyle(fields.style);
  }
  if (fields.tag !== undefined) {
    preds.tag = fields.tag.toLowerCase();
  }
  if (fields.min_rating !== undefined) {
    preds.min_rating = checkRating(fields.min_rating);
  }
  if (fields.max_rating !== undefined) {
    preds.max_rating = checkRating(fields.max_rating);
  }
  const low = preds.min_rating === undefined ? 0 : preds.min_rating;
  const high = preds.max_rating === undefined ? 100 : preds.max_rating;
  if (low > high) {
    preds.empty = true;
  }
  return preds;
}

function matches(record, preds) {
  // Apply every supplied predicate with short-circuit conjunctions.
  if (preds.empty) {
    return false;
  }
  if (preds.category !== undefined) {
    const wanted = preds.category === "" ? "-" : preds.category;
    if (record.categoryText() !== wanted) {
      return false;
    }
  }
  if (preds.style !== undefined && record.style !== preds.style) {
    return false;
  }
  if (preds.tag !== undefined && !record.tags.includes(preds.tag)) {
    return false;
  }
  if (preds.min_rating !== undefined && record.rating < preds.min_rating) {
    return false;
  }
  if (preds.max_rating !== undefined && record.rating > preds.max_rating) {
    return false;
  }
  return true;
}

function filterRows(registry, preds) {
  // Select matches and order them by rating, uses and identifier.
  const found = registry.values().filter((record) => matches(record, preds));
  found.sort((left, right) => {
    if (right.rating !== left.rating) {
      return right.rating - left.rating;
    }
    if (right.uses !== left.uses) {
      return right.uses - left.uses;
    }
    return left.fid < right.fid ? -1 : left.fid > right.fid ? 1 : 0;
  });
  return found;
}

function applyFilter(engine, fields) {
  // Render the FILTER result block for the supplied predicates.
  const preds = collectPredicates(fields);
  const rows = filterRows(engine.registry, preds);
  const lines = [`OK FILTER ${rows.length}`];
  for (const record of rows) {
    lines.push(record.toRow());
  }
  return { ok: true, lines, stop: false };
}

function applyLeaderboard(engine, fields) {
  // Rank the most used records, optionally restricted to one style.
  const raw = fields.k === undefined ? "" : fields.k;
  if (!/^[0-9]+$/.test(raw)) {
    throw createLexError("BAD_K");
  }
  let k = parseInt(raw, 10);
  if (k < 1) {
    throw createLexError("BAD_K");
  }
  k = Math.min(k, MAX_TOP_K);
  const style = fields.style === undefined ? null : decodeStyle(fields.style);
  const pool = [];
  for (const record of engine.registry.values()) {
    if (style !== null && record.style !== style) {
      continue;
    }
    pool.push(record);
  }
  pool.sort((left, right) => {
    if (right.uses !== left.uses) {
      return right.uses - left.uses;
    }
    if (right.rating !== left.rating) {
      return right.rating - left.rating;
    }
    return left.fid < right.fid ? -1 : left.fid > right.fid ? 1 : 0;
  });
  const picked = pool.slice(0, k);
  const lines = [`OK LEADERBOARD ${picked.length}`];
  for (let index = 0; index < picked.length; index += 1) {
    const record = picked[index];
    lines.push(`${index + 1} ${record.fid} ${record.uses} ${record.rating}`);
  }
  return { ok: true, lines, stop: false };
}

module.exports = {
  MAX_TOP_K,
  collectPredicates,
  matches,
  filterRows,
  applyFilter,
  applyLeaderboard
};
