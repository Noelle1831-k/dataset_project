"use strict";

function scoreOf(realm) {
  return (realm.gold + realm.food + realm.wood + realm.stone
    + 10 * realm.territory
    + 6 * realm.army()
    + 8 * realm.buildings()
    + 15 * realm.techs());
}

function compareRealms(a, b) {
  const scoreA = scoreOf(a);
  const scoreB = scoreOf(b);
  if (scoreA !== scoreB) {
    return scoreB - scoreA;
  }
  if (a.territory !== b.territory) {
    return b.territory - a.territory;
  }
  if (a.army() !== b.army()) {
    return b.army() - a.army();
  }
  if (a.kid < b.kid) {
    return -1;
  }
  if (a.kid > b.kid) {
    return 1;
  }
  return 0;
}

function ranked(store) {
  const realms = store.all();
  realms.sort(compareRealms);
  return realms;
}

function topK(store, limit) {
  const ordered = ranked(store);
  let capped = limit;
  if (capped > ordered.length) {
    capped = ordered.length;
  }
  const result = [];
  for (let i = 0; i < capped; i += 1) {
    result.push(ordered[i]);
  }
  return result;
}

function rankLines(store, limit) {
  const ordered = topK(store, limit);
  const lines = [];
  for (let i = 0; i < ordered.length; i += 1) {
    const realm = ordered[i];
    lines.push("RANK " + (i + 1) + " " + realm.kid + " "
      + scoreOf(realm) + " " + realm.territory);
  }
  lines.push("TOTAL " + ordered.length);
  return lines;
}

module.exports = { scoreOf, compareRealms, ranked, topK, rankLines };
