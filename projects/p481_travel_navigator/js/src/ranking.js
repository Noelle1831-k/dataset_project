"use strict";

const query = require("./query");

function reachableCounts(store) {
  const counts = new Map();
  for (const pid of store.places.keys()) {
    const graph = query.shortest(store, pid);
    let total = 0;
    for (const other of graph.dist.keys()) {
      if (other !== pid && graph.dist.get(other) < query.INF) {
        total += 1;
      }
    }
    counts.set(pid, total);
  }
  return counts;
}

function rank(store, limit) {
  if (store.places.size === 0) {
    return "RANK 0";
  }
  const reach = reachableCounts(store);
  const rows = [];
  for (const pid of store.places.keys()) {
    const place = store.places.get(pid);
    rows.push([-reach.get(pid), -place.landmark, -store.degree(pid), pid]);
  }
  rows.sort((a, b) => {
    if (a[0] !== b[0]) {
      return a[0] - b[0];
    }
    if (a[1] !== b[1]) {
      return a[1] - b[1];
    }
    if (a[2] !== b[2]) {
      return a[2] - b[2];
    }
    return a[3] - b[3];
  });
  const kept = rows.slice(0, limit);
  const parts = kept.map((row) => String(row[3]) + ":" + String(-row[0]));
  return "RANK " + String(kept.length) + " " + parts.join(" ");
}

module.exports = { reachableCounts, rank };
