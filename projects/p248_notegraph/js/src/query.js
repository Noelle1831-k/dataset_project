"use strict";

const { edgeKey } = require("./store");

const INF = 1e15;

function chain(best, node) {
  const ids = [];
  let cur = node;
  while (cur !== null) {
    ids.push(cur);
    cur = best[cur].prev;
  }
  ids.reverse();
  return ids;
}

function compareArrays(left, right) {
  const span = left.length < right.length ? left.length : right.length;
  for (let i = 0; i < span; i += 1) {
    if (left[i] !== right[i]) {
      return left[i] < right[i] ? -1 : 1;
    }
  }
  if (left.length === right.length) {
    return 0;
  }
  return left.length < right.length ? -1 : 1;
}

function keyBetter(best, left, right) {
  const a = best[left];
  const b = best[right];
  if (a.cost !== b.cost) {
    return a.cost < b.cost;
  }
  if (a.hops !== b.hops) {
    return a.hops < b.hops;
  }
  return compareArrays(chain(best, left), chain(best, right)) < 0;
}

function shortestPath(graph, src, dst) {
  const best = {};
  const ids = graph.nodeIds();
  for (let i = 0; i < ids.length; i += 1) {
    best[ids[i]] = { cost: INF, hops: 0, prev: null };
  }
  best[src].cost = 0;
  const visited = {};
  for (;;) {
    let pick = null;
    for (let i = 0; i < ids.length; i += 1) {
      const nodeId = ids[i];
      if (visited[nodeId] === true || best[nodeId].cost >= INF) {
        continue;
      }
      if (pick === null || keyBetter(best, nodeId, pick)) {
        pick = nodeId;
      }
    }
    if (pick === null) {
      break;
    }
    visited[pick] = true;
    if (pick === dst) {
      break;
    }
    const base = best[pick];
    const neighbours = graph.out[pick];
    for (let i = 0; i < neighbours.length; i += 1) {
      const nxt = neighbours[i];
      if (visited[nxt] === true) {
        continue;
      }
      const candCost = base.cost + graph.edges[edgeKey(pick, nxt)].weight;
      const candHops = base.hops + 1;
      const cur = best[nxt];
      let improve = false;
      if (candCost < cur.cost) {
        improve = true;
      } else if (candCost === cur.cost && candHops < cur.hops) {
        improve = true;
      } else if (candCost === cur.cost && candHops === cur.hops) {
        const fresh = chain(best, pick).concat([nxt]);
        if (compareArrays(fresh, chain(best, nxt)) < 0) {
          improve = true;
        }
      }
      if (improve) {
        cur.cost = candCost;
        cur.hops = candHops;
        cur.prev = pick;
      }
    }
  }
  if (best[dst].cost >= INF) {
    return null;
  }
  return { hops: best[dst].hops, cost: best[dst].cost, path: chain(best, dst) };
}

function formatPath(graph, src, dst) {
  if (!graph.hasNode(src) || !graph.hasNode(dst)) {
    return ["ERR NO_NODE"];
  }
  if (src === dst) {
    return ["PATH 0 0 " + src];
  }
  const found = shortestPath(graph, src, dst);
  if (found === null) {
    return ["ERR NO_PATH"];
  }
  return ["PATH " + found.hops + " " + found.cost + " " + found.path.join(" ")];
}

module.exports = { shortestPath, formatPath, compareArrays };
