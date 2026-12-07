"use strict";

const MAX_HOPS = 8;
const EXPANSION_LIMIT = 50000;

function byMode(state, mode) {
  const picked = [];
  for (const rid of state.idsSorted()) {
    const route = state.routes[rid];
    if (mode === "ALL" || route.mode === mode) {
      picked.push(route);
    }
  }
  return picked;
}

function byDuration(state, maxMin) {
  const picked = [];
  for (const rid of state.idsSorted()) {
    const route = state.routes[rid];
    if (route.dur <= maxMin) {
      picked.push(route);
    }
  }
  return picked;
}

function adjacency(state) {
  if (state.graphCache !== null && state.graphCache.rev === state.graphRev) {
    return state.graphCache.table;
  }
  const table = Object.create(null);
  for (const rid of state.idsSorted()) {
    const route = state.routes[rid];
    if (table[route.src] === undefined) {
      table[route.src] = [];
    }
    table[route.src].push(route);
  }
  for (const key of Object.keys(table)) {
    table[key].sort((left, right) => {
      if (left.dur !== right.dur) {
        return left.dur - right.dur;
      }
      if (left.cost !== right.cost) {
        return left.cost - right.cost;
      }
      return left.rid < right.rid ? -1 : 1;
    });
  }
  state.graphCache = { rev: state.graphRev, table: table };
  return table;
}

function isBetter(candidate, best) {
  if (best === null) {
    return true;
  }
  if (candidate.cost !== best.cost) {
    return candidate.cost < best.cost;
  }
  if (candidate.dur !== best.dur) {
    return candidate.dur < best.dur;
  }
  if (candidate.hops !== best.hops) {
    return candidate.hops < best.hops;
  }
  if (candidate.path !== best.path) {
    return candidate.path < best.path;
  }
  return false;
}

class Search {
  constructor(table, dst, maxMin, budget) {
    this.table = table;
    this.dst = dst;
    this.maxMin = maxMin;
    this.budget = budget;
    this.best = null;
    this.explored = 0;
    this.visited = Object.create(null);
  }

  walk(node, hops, cost, dur, path) {
    if (this.explored >= EXPANSION_LIMIT) {
      return;
    }
    if (node === this.dst && hops > 0) {
      const candidate = { cost: cost, dur: dur, hops: hops, path: path.join(",") };
      if (isBetter(candidate, this.best)) {
        this.best = candidate;
      }
      return;
    }
    if (hops >= MAX_HOPS) {
      return;
    }
    const edges = this.table[node];
    if (edges === undefined) {
      return;
    }
    for (const route of edges) {
      if (this.explored >= EXPANSION_LIMIT) {
        break;
      }
      this.explored += 1;
      const nextCost = cost + route.cost;
      const nextDur = dur + route.dur;
      if (nextCost > this.budget || nextDur > this.maxMin) {
        continue;
      }
      if (this.visited[route.dst] === true) {
        continue;
      }
      this.visited[route.dst] = true;
      path.push(route.rid);
      this.walk(route.dst, hops + 1, nextCost, nextDur, path);
      path.pop();
      delete this.visited[route.dst];
    }
  }
}

function planTrip(state, src, dst, maxMin, budget) {
  const left = src.toUpperCase();
  const right = dst.toUpperCase();
  if (left === right) {
    return "OK PLAN 0 0 0 -";
  }
  const search = new Search(adjacency(state), right, maxMin, budget);
  search.visited[left] = true;
  search.walk(left, 0, 0, 0, []);
  if (search.best === null) {
    return "ERR NO_ROUTE";
  }
  const best = search.best;
  return "OK PLAN " + String(best.hops) + " " + String(best.cost) + " " +
    String(best.dur) + " " + best.path;
}

module.exports = { MAX_HOPS, EXPANSION_LIMIT, byMode, byDuration, adjacency, planTrip, Search };
