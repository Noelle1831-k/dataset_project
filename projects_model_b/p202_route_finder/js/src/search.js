"use strict";

function edgeWeight(road, mode) {
  if (mode === "distance") return road.distance;
  if (mode === "time") return road.distance * (100 + road.traffic);
  return road.distance * (101 - road.quality);
}

function comparePaths(a, b) {
  const common = Math.min(a.length, b.length);
  for (let i = 0; i < common; i += 1) {
    if (a[i] < b[i]) return -1;
    if (a[i] > b[i]) return 1;
  }
  return a.length - b.length;
}

function pathsEqual(a, b) {
  if (a.length !== b.length) return false;
  for (let i = 0; i < a.length; i += 1) if (a[i] !== b[i]) return false;
  return true;
}

function compareQueue(a, b) {
  if (a.cost !== b.cost) return a.cost - b.cost;
  if (a.hops !== b.hops) return a.hops - b.hops;
  const pathOrder = comparePaths(a.path, b.path);
  if (pathOrder !== 0) return pathOrder;
  return a.node < b.node ? -1 : a.node > b.node ? 1 : 0;
}

function heapPush(heap, item) {
  heap.push(item);
  let at = heap.length - 1;
  while (at > 0) {
    const parent = Math.floor((at - 1) / 2);
    if (compareQueue(heap[parent], heap[at]) <= 0) break;
    [heap[parent], heap[at]] = [heap[at], heap[parent]];
    at = parent;
  }
}

function heapPop(heap) {
  const first = heap[0];
  const last = heap.pop();
  if (heap.length > 0 && last !== undefined) {
    heap[0] = last;
    let at = 0;
    while (true) {
      const left = at * 2 + 1;
      const right = left + 1;
      let best = at;
      if (left < heap.length && compareQueue(heap[left], heap[best]) < 0) best = left;
      if (right < heap.length && compareQueue(heap[right], heap[best]) < 0) best = right;
      if (best === at) break;
      [heap[best], heap[at]] = [heap[at], heap[best]];
      at = best;
    }
  }
  return first;
}

function findRoute(repository, start, goal, mode) {
  if (start === goal) {
    return { cost: 0, distance: 0, hops: 0, nodes: [start] };
  }
  const bestCost = new Map([[start, 0]]);
  const bestHops = new Map([[start, 0]]);
  const bestPath = new Map([[start, []]]);
  const queue = [];
  heapPush(queue, { cost: 0, hops: 0, path: [], node: start });
  while (queue.length > 0) {
    const state = heapPop(queue);
    if (state.cost !== bestCost.get(state.node)
        || state.hops !== bestHops.get(state.node)
        || !pathsEqual(state.path, bestPath.get(state.node))) continue;
    if (state.node === goal) break;
    for (const road of repository.outgoing(state.node)) {
      const nxt = road.to;
      const ncost = state.cost + edgeWeight(road, mode);
      const nhops = state.hops + 1;
      const npath = state.path.concat([road.id]);
      let better = !bestCost.has(nxt);
      if (!better) {
        if (ncost !== bestCost.get(nxt)) better = ncost < bestCost.get(nxt);
        else if (nhops !== bestHops.get(nxt)) better = nhops < bestHops.get(nxt);
        else better = comparePaths(npath, bestPath.get(nxt)) < 0;
      }
      if (better) {
        bestCost.set(nxt, ncost);
        bestHops.set(nxt, nhops);
        bestPath.set(nxt, npath);
        heapPush(queue, { cost: ncost, hops: nhops, path: npath, node: nxt });
      }
    }
  }
  if (!bestCost.has(goal)) return null;
  const nodes = [start];
  let totalDistance = 0;
  for (const rid of bestPath.get(goal)) {
    const road = repository.find(rid);
    nodes.push(road.to);
    totalDistance += road.distance;
  }
  return { cost: bestCost.get(goal), distance: totalDistance,
    hops: bestHops.get(goal), nodes };
}

function filterRoads(repository, criteria) {
  const rows = repository.allRoads().filter((road) => {
    if (criteria.fromNode !== null && road.from !== criteria.fromNode) return false;
    if (criteria.toNode !== null && road.to !== criteria.toNode) return false;
    if (road.quality < criteria.minQuality) return false;
    if (road.traffic > criteria.maxTraffic) return false;
    return true;
  });
  rows.sort((a, b) => {
    if (a.quality !== b.quality) return b.quality - a.quality;
    if (a.traffic !== b.traffic) return a.traffic - b.traffic;
    if (a.distance !== b.distance) return a.distance - b.distance;
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  });
  return rows.slice(0, criteria.limit);
}

function efficiencyScore(road) {
  return Math.floor(1000000 / (road.distance * (100 + road.traffic)));
}

function scoreForMode(road, mode) {
  if (mode === "quality") return road.quality;
  if (mode === "speed") return 100 - road.traffic;
  return efficiencyScore(road);
}

function leaderboard(repository, mode, limit) {
  const items = repository.allRoads().map((road) => ({
    road, score: scoreForMode(road, mode),
  }));
  items.sort((a, b) => {
    if (a.score !== b.score) return b.score - a.score;
    if (a.road.quality !== b.road.quality) return b.road.quality - a.road.quality;
    if (a.road.traffic !== b.road.traffic) return a.road.traffic - b.road.traffic;
    if (a.road.distance !== b.road.distance) return a.road.distance - b.road.distance;
    return a.road.id < b.road.id ? -1 : a.road.id > b.road.id ? 1 : 0;
  });
  return items.slice(0, limit);
}

module.exports = { findRoute, filterRoads, leaderboard, efficiencyScore };
