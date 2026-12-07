"use strict";

const { nodesOnCycle } = require("./query");

function degreeTable(store) {
  const result = new Map();
  for (const nid of store.allIds()) {
    result.set(nid, [0, 0]);
  }
  for (const edge of store.edges) {
    if (result.has(edge[0])) {
      result.get(edge[0])[0] += 1;
    }
    if (result.has(edge[1])) {
      result.get(edge[1])[1] += 1;
    }
  }
  return result;
}

function longestPath(store) {
  const ids = store.allIds();
  if (ids.length === 0) {
    return 0;
  }
  const bound = ids.length;
  const best = new Map();
  for (const nid of ids) {
    best.set(nid, 1);
  }
  let rounds = 0;
  while (rounds < bound) {
    let changed = false;
    for (const edge of store.edges) {
      const target = best.get(edge[1]);
      const source = best.get(edge[0]);
      if (target !== undefined && source !== undefined && target + 1 <= bound && source < target + 1) {
        best.set(edge[0], target + 1);
        changed = true;
      }
    }
    if (!changed) {
      break;
    }
    rounds += 1;
  }
  let maximum = 0;
  for (const nid of ids) {
    if (best.get(nid) > maximum) {
      maximum = best.get(nid);
    }
  }
  return maximum;
}

function orphanCount(store) {
  const table = degreeTable(store);
  let total = 0;
  for (const pair of table.values()) {
    if (pair[0] === 0 && pair[1] === 0) {
      total += 1;
    }
  }
  return total;
}

function averageFanoutBp(store) {
  const nodes = store.nodeCount();
  if (nodes === 0) {
    return 0;
  }
  return Math.floor((store.edgeCount() * 10000) / nodes);
}

function statsLine(store) {
  const nodes = store.nodeCount();
  const edges = store.edgeCount();
  const orphans = orphanCount(store);
  const depth = longestPath(store);
  const avgfan = averageFanoutBp(store);
  const cyclic = nodesOnCycle(store);
  return "OK STATS nodes=" + nodes + " edges=" + edges + " orphans=" + orphans +
    " maxdepth=" + depth + " avgfan_bp=" + avgfan + " cyclic=" + cyclic;
}

function impactLine(nid, dependents) {
  const parts = ["OK", "IMPACT", String(nid), String(dependents.length)];
  for (const other of dependents) {
    parts.push(String(other));
  }
  return parts.join(" ");
}

function cycleLine(cycle) {
  if (cycle === null) {
    return "OK CYCLE NONE";
  }
  const parts = ["OK", "CYCLE", String(cycle.length)];
  for (const nid of cycle) {
    parts.push(String(nid));
  }
  return parts.join(" ");
}

function rankLine(k, pairs) {
  const parts = ["OK", "RANK", String(k), String(pairs.length)];
  for (const pair of pairs) {
    parts.push(pair[0] + ":" + pair[1]);
  }
  return parts.join(" ");
}

module.exports = {
  degreeTable,
  longestPath,
  orphanCount,
  averageFanoutBp,
  statsLine,
  impactLine,
  cycleLine,
  rankLine,
};
