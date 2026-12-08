// Predicate filtering, range scans and top-K leaderboard ranking.
"use strict";

const { ERR_EMPTY, ERR_NOENT } = require("./domain");
const { renderOk, renderErr } = require("./metrics");

function compareRank(left, right) {
  const inLeft = left.inEdges.size;
  const inRight = right.inEdges.size;
  if (inLeft !== inRight) {
    return inRight - inLeft;
  }
  if (left.loc !== right.loc) {
    return right.loc - left.loc;
  }
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return 0;
}

function rankNodes(registry, k) {
  const nodes = registry.sortedNames().map((name) => registry.get(name));
  nodes.sort(compareRank);
  return nodes.slice(0, k);
}

function impactSet(registry, name) {
  const seen = new Set();
  const queue = [name];
  let head = 0;
  while (head < queue.length) {
    const cur = queue[head];
    head += 1;
    const node = registry.get(cur);
    if (node === undefined) {
      continue;
    }
    const preds = Array.from(node.inEdges).sort();
    for (let i = 0; i < preds.length; i += 1) {
      const src = preds[i];
      if (src === name) {
        continue;
      }
      if (!seen.has(src)) {
        seen.add(src);
        queue.push(src);
      }
    }
  }
  return Array.from(seen).sort();
}

function scanByLoc(registry, lo, hi) {
  const hits = [];
  registry.sortedNames().forEach((name) => {
    const node = registry.get(name);
    if (node === undefined) {
      return;
    }
    if (lo <= node.loc && node.loc <= hi) {
      hits.push(name);
    }
  });
  return hits;
}

function filterDegree(registry, minDegree) {
  const hits = [];
  registry.sortedNames().forEach((name) => {
    const node = registry.get(name);
    if (node === undefined) {
      return;
    }
    if (node.outEdges.size + node.inEdges.size >= minDegree) {
      hits.push(name);
    }
  });
  return hits;
}

function leaderboardLines(registry, k) {
  if (registry.isEmpty()) {
    return { ok: false, lines: [renderErr([ERR_EMPTY, "LEADERBOARD", String(k)])] };
  }
  const lines = [renderOk(["LEADERBOARD", String(k)])];
  let rank = 1;
  rankNodes(registry, k).forEach((node) => {
    lines.push(rank + " " + node.name + " in=" + node.inEdges.size + " out=" +
      node.outEdges.size + " loc=" + node.loc);
    rank += 1;
  });
  return { ok: true, lines };
}

function impactLines(registry, name) {
  const node = registry.get(name);
  if (node === undefined) {
    return { ok: false, lines: [renderErr([ERR_NOENT, "IMPACT", name])] };
  }
  const deps = impactSet(registry, name);
  const head = "IMPACT " + name + " dependents=" + deps.length + " direct=" +
    node.inEdges.size + " fanout=" + node.outEdges.size;
  const tail = "DEPENDENTS " + (deps.length === 0 ? "-" : deps.join(","));
  return { ok: true, lines: [renderOk([head]), tail] };
}

module.exports = {
  compareRank,
  rankNodes,
  impactSet,
  scanByLoc,
  filterDegree,
  leaderboardLines,
  impactLines,
};
