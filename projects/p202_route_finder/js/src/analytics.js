const { isIncident } = require("./query");

function find(parent, node) {
  while (parent.get(node) !== node) {
    parent.set(node, parent.get(parent.get(node)));
    node = parent.get(node);
  }
  return node;
}

function union(parent, rank, left, right) {
  let rootA = find(parent, left);
  let rootB = find(parent, right);
  if (rootA === rootB) {
    return false;
  }
  if (rank.get(rootA) < rank.get(rootB)) {
    const swap = rootA;
    rootA = rootB;
    rootB = swap;
  }
  parent.set(rootB, rootA);
  if (rank.get(rootA) === rank.get(rootB)) {
    rank.set(rootA, rank.get(rootA) + 1);
  }
  return true;
}

function components(store) {
  const nodes = store.nodeIds();
  if (nodes.length === 0) {
    return 0;
  }
  const parent = new Map();
  const rank = new Map();
  for (const node of nodes) {
    parent.set(node, node);
    rank.set(node, 0);
  }
  for (const road of store.all()) {
    union(parent, rank, road.a, road.b);
  }
  const roots = new Set();
  for (const node of nodes) {
    roots.add(find(parent, node));
  }
  return roots.size;
}

function networkStats(store) {
  const roads = store.all();
  const count = roads.length;
  if (count === 0) {
    return { roads: 0, nodes: 0, total: 0, avg: 0, min: 0, max: 0,
      incidents: 0, components: 0 };
  }
  let total = 0;
  let low = roads[0].distance;
  let high = roads[0].distance;
  let incidents = 0;
  for (const road of roads) {
    total += road.distance;
    low = Math.min(low, road.distance);
    high = Math.max(high, road.distance);
    if (isIncident(road)) {
      incidents += 1;
    }
  }
  return { roads: count, nodes: store.nodeIds().length, total,
    avg: Math.floor(total / count), min: low, max: high,
    incidents, components: components(store) };
}

module.exports = { networkStats };
