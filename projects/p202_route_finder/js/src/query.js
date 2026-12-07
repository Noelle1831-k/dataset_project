function edgeCost(road) {
  const factor = 10000 + (road.traffic - 1) * 600 + (10 - road.quality) * 400;
  return Math.floor((road.distance * factor) / 10000);
}

function comparePaths(left, right) {
  const size = Math.min(left.length, right.length);
  for (let index = 0; index < size; index += 1) {
    if (left[index] !== right[index]) {
      return left[index] - right[index];
    }
  }
  return left.length - right.length;
}

function compareStates(left, right) {
  if (left.cost !== right.cost) {
    return left.cost - right.cost;
  }
  if (left.hops !== right.hops) {
    return left.hops - right.hops;
  }
  return comparePaths(left.path, right.path);
}

function matchesFilters(road, minQuality, maxTraffic) {
  return road.quality >= minQuality && road.traffic <= maxTraffic;
}

function isIncident(road) {
  return road.traffic >= 8 || road.quality <= 3;
}

function shortestPath(store, src, dst) {
  const nodes = store.nodeIds();
  if (!nodes.includes(src) || !nodes.includes(dst)) {
    return { value: null, error: "NOT_FOUND" };
  }
  if (src === dst) {
    return { value: { cost: 0, hops: 0, path: [src] }, error: null };
  }
  const graph = store.adjacency();
  const best = new Map([[src, { cost: 0, hops: 0, path: [src] }]]);
  const done = new Set();
  while (done.size < nodes.length) {
    let current = -1;
    for (const node of nodes) {
      if (done.has(node) || !best.has(node)) {
        continue;
      }
      if (current === -1 || compareStates(best.get(node), best.get(current)) < 0) {
        current = node;
      }
    }
    if (current === -1) {
      break;
    }
    done.add(current);
    if (current === dst) {
      break;
    }
    const base = best.get(current);
    for (const edge of graph.get(current) || []) {
      if (done.has(edge.node)) {
        continue;
      }
      const candidate = { cost: base.cost + edgeCost(edge.road),
        hops: base.hops + 1, path: base.path.concat([edge.node]) };
      if (!best.has(edge.node) || compareStates(candidate, best.get(edge.node)) < 0) {
        best.set(edge.node, candidate);
      }
    }
  }
  if (!best.has(dst) || !done.has(dst)) {
    return { value: null, error: "NO_ROUTE" };
  }
  return { value: best.get(dst), error: null };
}

module.exports = { edgeCost, matchesFilters, isIncident, shortestPath };
