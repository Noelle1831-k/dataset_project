"use strict";

const INF = 1e18;

function less(a, b) {
  if (a[0] !== b[0]) {
    return a[0] < b[0];
  }
  if (a[1] !== b[1]) {
    return a[1] < b[1];
  }
  return a[2] < b[2];
}

class MinHeap {
  constructor() {
    this.data = [];
  }

  size() {
    return this.data.length;
  }

  push(item) {
    const data = this.data;
    data.push(item);
    let index = data.length - 1;
    while (index > 0) {
      const parent = (index - 1) >> 1;
      if (!less(data[index], data[parent])) {
        break;
      }
      const swap = data[index];
      data[index] = data[parent];
      data[parent] = swap;
      index = parent;
    }
  }

  pop() {
    const data = this.data;
    const top = data[0];
    const last = data.pop();
    if (data.length > 0) {
      data[0] = last;
      let index = 0;
      while (true) {
        const left = index * 2 + 1;
        const right = index * 2 + 2;
        let best = index;
        if (left < data.length && less(data[left], data[best])) {
          best = left;
        }
        if (right < data.length && less(data[right], data[best])) {
          best = right;
        }
        if (best === index) {
          break;
        }
        const swap = data[index];
        data[index] = data[best];
        data[best] = swap;
        index = best;
      }
    }
    return top;
  }
}

function buildAdj(store) {
  const adj = new Map();
  for (const pid of store.places.keys()) {
    adj.set(pid, []);
  }
  for (const route of store.routes.values()) {
    if (!adj.has(route.src) || !adj.has(route.dst)) {
      continue;
    }
    adj.get(route.src).push([route.dst, route.minutes]);
    adj.get(route.dst).push([route.src, route.minutes]);
  }
  return adj;
}

function shortest(store, start) {
  const adj = buildAdj(store);
  const dist = new Map();
  const hops = new Map();
  const prev = new Map();
  for (const pid of adj.keys()) {
    dist.set(pid, INF);
    hops.set(pid, INF);
    prev.set(pid, 0);
  }
  if (!adj.has(start)) {
    return { dist, hops, prev };
  }
  dist.set(start, 0);
  hops.set(start, 0);
  const heap = new MinHeap();
  heap.push([0, 0, start]);
  while (heap.size() > 0) {
    const [cur, used, node] = heap.pop();
    if (cur > dist.get(node) || (cur === dist.get(node) && used > hops.get(node))) {
      continue;
    }
    for (const [nxt, weight] of adj.get(node)) {
      const nd = cur + weight;
      const nh = used + 1;
      const better = nd < dist.get(nxt) || (nd === dist.get(nxt) && nh < hops.get(nxt));
      if (better) {
        dist.set(nxt, nd);
        hops.set(nxt, nh);
        prev.set(nxt, node);
        heap.push([nd, nh, nxt]);
      } else if (nd === dist.get(nxt) && nh === hops.get(nxt) && node < prev.get(nxt)) {
        prev.set(nxt, node);
      }
    }
  }
  return { dist, hops, prev };
}

function route(store, src, dst) {
  if (src === dst) {
    return "ROUTE 0 0 " + String(src);
  }
  const graph = shortest(store, src);
  if (graph.dist.get(dst) >= INF) {
    return "ERR NO_PATH";
  }
  const path = [];
  let node = dst;
  let guard = 0;
  while (node !== 0 && guard <= store.places.size + 1) {
    path.push(node);
    if (node === src) {
      break;
    }
    node = graph.prev.get(node) || 0;
    guard += 1;
  }
  if (path.length === 0 || path[path.length - 1] !== src) {
    return "ERR NO_PATH";
  }
  path.reverse();
  return "ROUTE " + String(graph.dist.get(dst)) + " " + String(graph.hops.get(dst)) +
    " " + path.join(" ");
}

function nearby(store, pid, k) {
  const graph = shortest(store, pid);
  const found = [];
  for (const other of graph.dist.keys()) {
    if (other === pid) {
      continue;
    }
    if (graph.dist.get(other) < INF) {
      found.push([graph.dist.get(other), other]);
    }
  }
  found.sort((a, b) => {
    if (a[0] !== b[0]) {
      return a[0] - b[0];
    }
    return a[1] - b[1];
  });
  const kept = found.slice(0, k);
  if (kept.length === 0) {
    return "NEARBY 0";
  }
  const parts = kept.map(([dist, other]) => String(other) + ":" + String(dist));
  return "NEARBY " + String(kept.length) + " " + parts.join(" ");
}

module.exports = { INF, MinHeap, buildAdj, shortest, route, nearby };
