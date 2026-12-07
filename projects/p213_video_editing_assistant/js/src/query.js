"use strict";

const { scoreOf } = require("./ranking");

function idCompare(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function listClips(store, minScore) {
  const matches = [];
  for (const item of store.items.values()) {
    const score = scoreOf(item);
    if (score >= minScore) {
      matches.push(item);
    }
  }
  matches.sort(idCompare);
  return matches;
}

function clipRow(item) {
  return `${item.id} ${item.duration_ms} ${item.quality} ${item.cuts} ` +
    `${item.cut_ms} ${item.transition_ms} ${item.boost} ${scoreOf(item)}`;
}

function formatListing(matches) {
  const lines = [`LIST ${matches.length}`];
  for (const item of matches) {
    lines.push(clipRow(item));
  }
  return lines;
}

module.exports = { idCompare, listClips, clipRow, formatListing };
