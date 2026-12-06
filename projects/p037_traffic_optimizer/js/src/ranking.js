"use strict";

const { argumentCount, inRange, parseIntToken, validMode } = require("./parser");
const { MAX_NODE } = require("./store");

const INF = 1e30;

function edgeTime(road) {
  let effective = Math.floor((road.speed * (10 - road.congestion)) / 10);
  if (effective < 1) {
    effective = 1;
  }
  const freeFlow = Math.floor((road.distance * 3600 + effective - 1) / effective);
  return freeFlow + 300 * road.accidents;
}

function edgeCost(road, mode) {
  if (mode === "shortest") {
    return road.distance;
  }
  if (mode === "balanced") {
    return road.distance * 100 + edgeTime(road);
  }
  return edgeTime(road);
}

class MinHeap {
  constructor() {
    this.items = [];
  }

  size() {
    return this.items.length;
  }

  less(left, right) {
    if (left.cost !== right.cost) {
      return left.cost < right.cost;
    }
    if (left.hops !== right.hops) {
      return left.hops < right.hops;
    }
    if (left.path !== right.path) {
      return left.path < right.path;
    }
    return left.node < right.node;
  }

  push(item) {
    this.items.push(item);
    let index = this.items.length - 1;
    while (index > 0) {
      const parent = Math.floor((index - 1) / 2);
      if (!this.less(this.items[index], this.items[parent])) {
        break;
      }
      const swap = this.items[parent];
      this.items[parent] = this.items[index];
      this.items[index] = swap;
      index = parent;
    }
  }

  pop() {
    const first = this.items[0];
    const last = this.items.pop();
    if (this.items.length > 0) {
      this.items[0] = last;
      let index = 0;
      while (true) {
        const left = index * 2 + 1;
        const right = left + 1;
        if (left >= this.items.length) {
          break;
        }
        let best = left;
        if (right < this.items.length && this.less(this.items[right], this.items[left])) {
          best = right;
        }
        if (!this.less(this.items[best], this.items[index])) {
          break;
        }
        const swap = this.items[index];
        this.items[index] = this.items[best];
        this.items[best] = swap;
        index = best;
      }
    }
    return first;
  }
}

function isBetter(newCost, newHops, newPath, target, costs, hops, paths) {
  if (newCost !== costs[target]) {
    return newCost < costs[target];
  }
  if (newHops !== hops[target]) {
    return newHops < hops[target];
  }
  return newPath < paths[target];
}

function bestRoute(store, start, finish, mode) {
  if (start === finish) {
    return {
      cost: 0,
      distance: 0,
      time: 0,
      hops: 0,
      path: String(start),
      roads: [],
    };
  }
  const costs = new Array(MAX_NODE + 1).fill(INF);
  const hops = new Array(MAX_NODE + 1).fill(INF);
  const paths = new Array(MAX_NODE + 1).fill("");
  const previous = new Array(MAX_NODE + 1).fill(0);
  const previousRoad = new Array(MAX_NODE + 1).fill(0);
  costs[start] = 0;
  hops[start] = 0;
  paths[start] = String(start);
  const heap = new MinHeap();
  heap.push({ cost: 0, hops: 0, path: String(start), node: start });
  while (heap.size() > 0) {
    const current = heap.pop();
    const node = current.node;
    if (current.cost !== costs[node] || current.hops !== hops[node] || current.path !== paths[node]) {
      continue;
    }
    if (node === finish) {
      break;
    }
    for (let i = 0; i < store.roads.length; i += 1) {
      const road = store.roads[i];
      if (!road.active || road.src !== node) {
        continue;
      }
      const target = road.dst;
      const newCost = current.cost + edgeCost(road, mode);
      const newHops = current.hops + 1;
      const newPath = current.path + ">" + String(target);
      if (isBetter(newCost, newHops, newPath, target, costs, hops, paths)) {
        costs[target] = newCost;
        hops[target] = newHops;
        paths[target] = newPath;
        previous[target] = node;
        previousRoad[target] = road.roadId;
        heap.push({ cost: newCost, hops: newHops, path: newPath, node: target });
      }
    }
  }
  if (costs[finish] === INF) {
    return null;
  }
  const roadIds = [];
  let totalDistance = 0;
  let totalTime = 0;
  let cursor = finish;
  while (cursor !== start) {
    const roadId = previousRoad[cursor];
    const road = store.find(roadId);
    if (road === null) {
      return null;
    }
    roadIds.push(roadId);
    totalDistance += road.distance;
    totalTime += edgeTime(road);
    cursor = previous[cursor];
  }
  roadIds.reverse();
  return {
    cost: costs[finish],
    distance: totalDistance,
    time: totalTime,
    hops: hops[finish],
    path: paths[finish],
    roads: roadIds,
  };
}

function routeRequest(args) {
  if (!argumentCount(args, 3)) {
    return { error: "ERR ARGS" };
  }
  const first = parseIntToken(args[0]);
  const second = parseIntToken(args[1]);
  if (first === null || second === null) {
    return { error: "ERR ARGS" };
  }
  if (!inRange(first, 1, MAX_NODE) || !inRange(second, 1, MAX_NODE)) {
    return { error: "ERR RANGE" };
  }
  if (!validMode(args[2])) {
    return { error: "ERR MODE" };
  }
  return { error: null, start: first, finish: second, mode: args[2] };
}

function cmdRoute(store, args) {
  const request = routeRequest(args);
  if (request.error !== null) {
    return request.error;
  }
  const route = bestRoute(store, request.start, request.finish, request.mode);
  if (route === null) {
    return "ERR NOPATH";
  }
  return "ROUTE " + String(route.cost) + " " + String(route.distance) + " " + String(route.time) + " " + route.path;
}

function cmdAlt(store, args) {
  const request = routeRequest(args);
  if (request.error !== null) {
    return request.error;
  }
  const best = bestRoute(store, request.start, request.finish, request.mode);
  if (best === null) {
    return "ERR NOPATH";
  }
  const candidates = [];
  const seen = new Set([best.path]);
  for (let i = 0; i < best.roads.length; i += 1) {
    const road = store.find(best.roads[i]);
    if (road === null) {
      continue;
    }
    road.active = false;
    const alternative = bestRoute(store, request.start, request.finish, request.mode);
    road.active = true;
    if (alternative !== null && !seen.has(alternative.path)) {
      seen.add(alternative.path);
      candidates.push(alternative);
    }
  }
  candidates.sort((left, right) => {
    if (left.cost !== right.cost) {
      return left.cost < right.cost ? -1 : 1;
    }
    if (left.hops !== right.hops) {
      return left.hops < right.hops ? -1 : 1;
    }
    if (left.path === right.path) {
      return 0;
    }
    return left.path < right.path ? -1 : 1;
  });
  const selected = candidates.slice(0, 2);
  let answer = "ALT " + String(selected.length);
  for (let i = 0; i < selected.length; i += 1) {
    const route = selected[i];
    answer += " " + String(route.cost) + " " + String(route.distance) + " " + String(route.time) + " " + route.path;
  }
  return answer;
}

module.exports = { edgeTime, edgeCost, bestRoute, cmdRoute, cmdAlt };
