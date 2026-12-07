"use strict";

// Deterministic multi-key ordering and top-K selection.

const { formatOffer, formatRanked } = require("./query");

const TOP_LIMIT = 100;

function compare(a, b) {
  const ta = a.total();
  const tb = b.total();
  if (ta < tb) {
    return -1;
  }
  if (ta > tb) {
    return 1;
  }
  if (a.rating > b.rating) {
    return -1;
  }
  if (a.rating < b.rating) {
    return 1;
  }
  if (a.oid < b.oid) {
    return -1;
  }
  if (a.oid > b.oid) {
    return 1;
  }
  return 0;
}

function sortOffers(rows) {
  const ordered = rows.slice();
  ordered.sort(compare);
  return ordered;
}

function topK(rows, k) {
  const ordered = sortOffers(rows);
  if (k >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, k);
}

function rankLines(rows) {
  const lines = [];
  let pos = 1;
  for (const offer of rows) {
    lines.push(formatRanked(pos, offer));
    pos += 1;
  }
  return lines;
}

function cheapest(rows) {
  if (rows.length === 0) {
    return null;
  }
  return sortOffers(rows)[0];
}

function listingLines(rows) {
  const lines = [];
  for (const offer of sortOffers(rows)) {
    lines.push(formatOffer(offer));
  }
  return lines;
}

module.exports = { TOP_LIMIT, compare, sortOffers, topK, rankLines, cheapest, listingLines };
