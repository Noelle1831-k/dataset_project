"use strict";

const { History } = require("./history");

const MIN_DIST = 1;
const MAX_DIST = 100000;
const MIN_DUR = 1;
const MAX_DUR = 100000;
const MIN_COST = 0;
const MAX_COST = 1000000;

class Route {
  constructor(rid, mode, src, dst, dist, dur, cost, seq) {
    this.rid = rid;
    this.mode = mode;
    this.src = src;
    this.dst = dst;
    this.dist = dist;
    this.dur = dur;
    this.cost = cost;
    this.seq = seq || 0;
  }

  clone() {
    return new Route(this.rid, this.mode, this.src, this.dst,
      this.dist, this.dur, this.cost, this.seq);
  }

  applyMetrics(dist, dur, cost) {
    this.dist = dist;
    this.dur = dur;
    this.cost = cost;
  }
}

class Store {
  constructor() {
    this.routes = Object.create(null);
    this.stamp = 0;
    this.history = new History();
    this.graphRev = 0;
    this.graphCache = null;
  }

  nextStamp() {
    this.stamp += 1;
    return this.stamp;
  }

  count() {
    return Object.keys(this.routes).length;
  }

  has(rid) {
    return Object.prototype.hasOwnProperty.call(this.routes, rid);
  }

  get(rid) {
    if (this.has(rid)) {
      return this.routes[rid];
    }
    return null;
  }

  put(route) {
    this.routes[route.rid] = route;
    this.graphRev += 1;
    this.graphCache = null;
  }

  drop(rid) {
    if (!this.has(rid)) {
      return null;
    }
    const old = this.routes[rid];
    delete this.routes[rid];
    this.graphRev += 1;
    this.graphCache = null;
    return old;
  }

  invalidate() {
    this.graphRev += 1;
    this.graphCache = null;
  }

  idsSorted() {
    return Object.keys(this.routes).sort();
  }
}

module.exports = {
  Route,
  Store,
  MIN_DIST,
  MAX_DIST,
  MIN_DUR,
  MAX_DUR,
  MIN_COST,
  MAX_COST
};
