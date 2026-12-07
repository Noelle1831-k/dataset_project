"use strict";

// Deterministic multi-key ranking: brightness descending, identifier ascending.

const analytics = require("./analytics");

function scored(store, ids) {
  const entries = [];
  for (let idx = 0; idx < ids.length; idx += 1) {
    const image = store.get(ids[idx]);
    const tone = analytics.meanLuma(image);
    entries.push({ tone: tone, ident: ids[idx] });
  }
  return entries;
}

function ranked(store, ids) {
  const entries = scored(store, ids);
  entries.sort((left, right) => {
    if (left.tone !== right.tone) {
      return right.tone - left.tone;
    }
    if (left.ident < right.ident) {
      return -1;
    }
    if (left.ident > right.ident) {
      return 1;
    }
    return 0;
  });
  return entries;
}

function top(store, ids, limit) {
  const entries = ranked(store, ids);
  if (limit < entries.length) {
    return entries.slice(0, limit);
  }
  return entries;
}

function rankLine(store, ids, limit) {
  const picked = top(store, ids, limit);
  const parts = ["OK RANK " + picked.length];
  for (let idx = 0; idx < picked.length; idx += 1) {
    parts.push(picked[idx].ident + ":" + picked[idx].tone);
  }
  return parts.join(" ");
}

function listLine(ids) {
  const parts = ["OK LIST " + ids.length];
  for (let idx = 0; idx < ids.length; idx += 1) {
    parts.push(ids[idx]);
  }
  return parts.join(" ");
}

module.exports = { scored: scored, ranked: ranked, top: top, rankLine: rankLine, listLine: listLine };
