"use strict";

function cloneRoute(route) {
  return {
    id: route.id,
    mode: route.mode,
    origin: route.origin,
    dest: route.dest,
    dist: route.dist,
    minutes: route.minutes,
    cost: route.cost,
    traffic: route.traffic,
  };
}

class RouteStore {
  constructor() {
    this.routes = {};
  }

  get(rid) {
    return this.routes[rid];
  }

  has(rid) {
    return Object.prototype.hasOwnProperty.call(this.routes, rid);
  }

  put(route) {
    this.routes[route.id] = cloneRoute(route);
  }

  remove(rid) {
    delete this.routes[rid];
  }

  count() {
    return Object.keys(this.routes).length;
  }

  ids() {
    return Object.keys(this.routes).sort();
  }

  snapshot() {
    const saved = {};
    for (const rid of Object.keys(this.routes)) {
      saved[rid] = cloneRoute(this.routes[rid]);
    }
    return saved;
  }

  restore(saved) {
    this.routes = {};
    for (const rid of Object.keys(saved)) {
      this.routes[rid] = cloneRoute(saved[rid]);
    }
  }
}

module.exports = { RouteStore, cloneRoute };
