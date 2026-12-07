"use strict";

const { valueOf } = require("./analytics");

function metricOf(leg, key) {
  if (key === "cost") {
    return leg.cost;
  }
  if (key === "dist") {
    return leg.dist;
  }
  if (key === "dur") {
    return leg.end - leg.start;
  }
  return valueOf(leg);
}

function rankRoutes(store, k, key) {
  const rows = [];
  for (const rid of store.sortedIds()) {
    rows.push({ metric: metricOf(store.get(rid), key), id: rid });
  }
  rows.sort((a, b) => {
    if (a.metric !== b.metric) {
      return b.metric - a.metric;
    }
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  });
  const kept = rows.slice(0, k);
  const lines = ["RANK " + kept.length];
  for (let i = 0; i < kept.length; i += 1) {
    lines.push("R " + (i + 1) + " " + kept[i].id + " " + kept[i].metric);
  }
  lines.push("END");
  return lines;
}

function better(cand, base) {
  if (cand[0] !== base[0]) {
    return cand[0] > base[0];
  }
  if (cand[1] !== base[1]) {
    return cand[1] < base[1];
  }
  if (cand[2] !== base[2]) {
    return cand[2] < base[2];
  }
  return cand[3] < base[3];
}

function planTrip(store, winStart, winEnd) {
  const cands = [];
  for (const rid of store.sortedIds()) {
    const leg = store.get(rid);
    if (leg.start >= winStart && leg.end <= winEnd) {
      cands.push(leg);
    }
  }
  cands.sort((a, b) => {
    if (a.end !== b.end) {
      return a.end - b.end;
    }
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  });
  const n = cands.length;
  const prev = new Array(n).fill(0);
  for (let i = 0; i < n; i += 1) {
    let ptr = 0;
    let j = i - 1;
    while (j >= 0) {
      if (cands[j].end <= cands[i].start) {
        ptr = j + 1;
        break;
      }
      j -= 1;
    }
    prev[i] = ptr;
  }
  const val = new Array(n + 1).fill(0);
  const cost = new Array(n + 1).fill(0);
  const cnt = new Array(n + 1).fill(0);
  const seqsum = new Array(n + 1).fill(0);
  const dist = new Array(n + 1).fill(0);
  const take = new Array(n + 1).fill(false);
  for (let i = 1; i <= n; i += 1) {
    const leg = cands[i - 1];
    const anchor = prev[i - 1];
    const cand = [val[anchor] + valueOf(leg), cost[anchor] + leg.cost,
      cnt[anchor] + 1, seqsum[anchor] + leg.seq];
    const base = [val[i - 1], cost[i - 1], cnt[i - 1], seqsum[i - 1]];
    if (better(cand, base)) {
      val[i] = cand[0];
      cost[i] = cand[1];
      cnt[i] = cand[2];
      seqsum[i] = cand[3];
      dist[i] = dist[anchor] + leg.dist;
      take[i] = true;
    } else {
      val[i] = base[0];
      cost[i] = base[1];
      cnt[i] = base[2];
      seqsum[i] = base[3];
      dist[i] = dist[i - 1];
      take[i] = false;
    }
  }
  const chosen = [];
  let cursor = n;
  while (cursor > 0) {
    if (take[cursor]) {
      chosen.push(cands[cursor - 1]);
      cursor = prev[cursor - 1];
    } else {
      cursor -= 1;
    }
  }
  chosen.sort((a, b) => {
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  });
  const lines = ["PLAN " + val[n] + " " + cost[n] + " " + cnt[n] + " " + dist[n]];
  for (const leg of chosen) {
    lines.push("P " + leg.id);
  }
  lines.push("END");
  return lines;
}

module.exports = { metricOf, rankRoutes, better, planTrip };
