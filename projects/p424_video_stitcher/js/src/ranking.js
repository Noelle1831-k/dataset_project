"use strict";

const parser = require("./parser");
const storeLib = require("./store");

const KEYS = ["dur", "tier", "trans", "cost"];

function rankValue(clip, key, cost) {
  if (key === "dur") {
    return clip.dur;
  }
  if (key === "tier") {
    return clip.tier;
  }
  if (key === "trans") {
    return clip.trans;
  }
  if (key === "cost") {
    return cost;
  }
  return 0;
}

function isAscending(key) {
  return key === "trans";
}

function orderedCandidates(store, key) {
  const clips = store.ordered();
  const rows = [];
  for (let pos = 0; pos < clips.length; pos += 1) {
    const clip = clips[pos];
    rows.push({ id: clip.id, value: rankValue(clip, key, storeLib.costAt(store, pos)) });
  }
  return rows;
}

function sortRows(rows, key) {
  const asc = isAscending(key);
  return rows.sort((a, b) => {
    if (a.value !== b.value) {
      if (asc) {
        return a.value < b.value ? -1 : 1;
      }
      return a.value > b.value ? -1 : 1;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
}

function topK(store, k, key) {
  const rows = sortRows(orderedCandidates(store, key), key);
  let limit = k;
  if (limit > rows.length) {
    limit = rows.length;
  }
  return rows.slice(0, limit);
}

function cmdRank(store, args) {
  if (args.length !== 2) {
    return parser.err("ARGS");
  }
  const k = parser.parseUint(args[0], 0, 1000);
  if (k === null) {
    return parser.err("NUM");
  }
  const key = args[1];
  if (KEYS.indexOf(key) < 0) {
    return parser.err("DOMAIN");
  }
  const picked = topK(store, k, key);
  const parts = [];
  for (let i = 0; i < picked.length; i += 1) {
    parts.push(picked[i].id + ":" + picked[i].value);
  }
  const head = "OK " + picked.length;
  if (parts.length === 0) {
    return head;
  }
  return head + " " + parts.join(" ");
}

function bestCostId(store) {
  const clips = store.ordered();
  if (clips.length === 0) {
    return "-";
  }
  let bestId = null;
  let bestVal = -1;
  for (let pos = 0; pos < clips.length; pos += 1) {
    const cid = clips[pos].id;
    const val = storeLib.costAt(store, pos);
    if (val > bestVal) {
      bestVal = val;
      bestId = cid;
    } else if (val === bestVal && bestId !== null && cid < bestId) {
      bestId = cid;
    }
  }
  return bestId;
}

module.exports = { KEYS, rankValue, isAscending, orderedCandidates, sortRows, topK, cmdRank, bestCostId };
