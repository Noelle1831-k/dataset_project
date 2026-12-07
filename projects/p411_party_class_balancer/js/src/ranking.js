"use strict";

const { expectArgs, parseInteger } = require("./parser");

function rating(rec) {
  return rec.power * 100 + rec.synergy * 10 - rec.cost;
}

function roleBonus(distinct) {
  if (distinct >= 4) { return 150; }
  if (distinct === 3) { return 80; }
  if (distinct === 2) { return 30; }
  return 0;
}

function topRecords(store, tokens) {
  const args = expectArgs(tokens, 2);
  if (args === null) { return "ERR SYNTAX"; }
  const limit = parseInteger(args[0], 1, 15);
  if (limit === null) { return "ERR RANGE"; }
  const ranked = store.ordered().sort((a, b) => {
    const diff = rating(b) - rating(a);
    return diff !== 0 ? diff : (a.id < b.id ? -1 : a.id > b.id ? 1 : 0);
  }).slice(0, limit);
  if (ranked.length === 0) { return "TOP NONE"; }
  const parts = ranked.map((rec) => rec.id + ":" + rating(rec));
  return "TOP " + ranked.length + " " + parts.join(" ");
}

function bestParty(store, tokens) {
  const args = expectArgs(tokens, 3);
  if (args === null) { return "ERR SYNTAX"; }
  const budget = parseInteger(args[0], 0, 1000000000);
  const size = parseInteger(args[1], 1, 15);
  if (budget === null || size === null) { return "ERR RANGE"; }
  const items = store.ordered();
  const n = items.length;
  if (size > n) { return "PARTY NONE"; }
  let best = null;
  for (let mask = 0; mask < (1 << n); mask += 1) {
    let bits = mask;
    let count = 0;
    while (bits !== 0) { count += bits & 1; bits >>= 1; }
    if (count !== size) { continue; }
    let power = 0;
    let cost = 0;
    let synergy = 0;
    const roles = new Set();
    const chosen = [];
    for (let index = 0; index < n; index += 1) {
      if ((mask & (1 << index)) === 0) { continue; }
      const rec = items[index];
      power += rec.power;
      cost += rec.cost;
      synergy += rec.synergy;
      roles.add(rec.role);
      chosen.push(rec.id);
    }
    if (cost > budget) { continue; }
    const score = power + synergy + roleBonus(roles.size);
    const ids = chosen.join(",");
    if (best === null || score > best[0] ||
        (score === best[0] && cost < best[1]) ||
        (score === best[0] && cost === best[1] && ids < best[2])) {
      best = [score, cost, ids];
    }
  }
  if (best === null) { return "PARTY NONE"; }
  return "PARTY " + best[0] + " " + best[1] + " " + best[2];
}

module.exports = { rating, roleBonus, topRecords, bestParty };
