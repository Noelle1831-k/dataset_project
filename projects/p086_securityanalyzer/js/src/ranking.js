"use strict";

const { assetFindings } = require("./query");
const { compareId } = require("./store");

function assetScore(store, asset) {
  let raw = 0;
  for (const vuln of assetFindings(store, asset.aid, true)) {
    raw += vuln.severity * vuln.scoreBp * asset.tier;
  }
  return Math.floor(raw / 1000);
}

function scoreRows(store) {
  const rows = [];
  for (const aid of store.assetIds()) {
    const asset = store.asset(aid);
    rows.push({ aid, score: assetScore(store, asset) });
  }
  return rows;
}

function rankAssets(store, k) {
  const rows = scoreRows(store);
  rows.sort((left, right) => {
    if (right.score !== left.score) {
      return right.score - left.score;
    }
    return compareId(left.aid, right.aid);
  });
  let limit = k;
  if (limit > rows.length) {
    limit = rows.length;
  }
  const lines = [];
  for (let pos = 0; pos < limit; pos += 1) {
    const row = rows[pos];
    lines.push(`RANK ${pos + 1} ${row.aid} ${row.score}`);
  }
  lines.push(`END ${limit}`);
  return lines;
}

function bestAsset(store) {
  const rows = scoreRows(store);
  if (rows.length === 0) {
    return null;
  }
  let best = rows[0];
  for (let i = 1; i < rows.length; i += 1) {
    const row = rows[i];
    if (row.score > best.score) {
      best = row;
    } else if (row.score === best.score && row.aid < best.aid) {
      best = row;
    }
  }
  return best;
}

module.exports = { assetScore, scoreRows, rankAssets, bestAsset };
