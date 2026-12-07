"use strict";
// Stateful registration, mutation, removal, and canonical path planning.
const {
  CityError, buildStation, buildRoute, checkedInt, checkedStatus, effectiveMinutes
} = require("./domain");

function compareLabels(left, right) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] < right[index]) return -1;
    if (left[index] > right[index]) return 1;
  }
  return 0;
}

function createEngine(registry, journal) {
  journal.reset(registry.snapshot());

  function register(params) {
    if (params.entity === "station") {
      const item = buildStation(params);
      registry.addStation(item);
      journal.record(registry.snapshot());
      return ["OK REGISTERED type=station id=" + item.id];
    }
    if (params.entity === "route") {
      const item = buildRoute(params);
      if (!registry.station(item.from) || !registry.station(item.to)) {
        throw new CityError("NOT_FOUND");
      }
      registry.addRoute(item);
      journal.record(registry.snapshot());
      return ["OK REGISTERED type=route id=" + item.id];
    }
    throw new CityError("ARG");
  }

  function update(params) {
    const routeId = params.id;
    const current = registry.route(routeId);
    if (!current) throw new CityError("NOT_FOUND");
    const mutable = ["minutes", "traffic", "status", "fare", "distance", "emission"]
      .filter((key) => Object.hasOwn(params, key));
    if (mutable.length === 0) throw new CityError("ARG");
    const staged = { ...current };
    if (Object.hasOwn(params, "minutes")) staged.minutes = checkedInt(params.minutes, 1, 1440);
    if (Object.hasOwn(params, "traffic")) staged.traffic = checkedInt(params.traffic, 0, 5000);
    if (Object.hasOwn(params, "status")) staged.status = checkedStatus(params.status);
    if (Object.hasOwn(params, "fare")) staged.fare = checkedInt(params.fare, 0, 100000);
    if (Object.hasOwn(params, "distance")) staged.distance = checkedInt(params.distance, 1, 100000);
    if (Object.hasOwn(params, "emission")) staged.emission = checkedInt(params.emission, 0, 100000);
    registry.removeRoute(routeId);
    registry.addRoute(staged);
    journal.record(registry.snapshot());
    return ["OK UPDATED id=" + routeId];
  }

  function remove(params) {
    const entityId = params.id;
    if (registry.route(entityId)) {
      registry.removeRoute(entityId);
      journal.record(registry.snapshot());
      return ["OK REMOVED id=" + entityId + " cascaded=0"];
    }
    if (registry.station(entityId)) {
      const cascaded = registry.removeStation(entityId);
      journal.record(registry.snapshot());
      return ["OK REMOVED id=" + entityId + " cascaded=" + cascaded.length];
    }
    throw new CityError("NOT_FOUND");
  }

  function plan(params) {
    const origin = params.from;
    const target = params.to;
    const preference = params.preference;
    if (!["fast", "cheap", "green"].includes(preference)) throw new CityError("ARG");
    if (!registry.station(origin) || !registry.station(target)) throw new CityError("NOT_FOUND");
    if (origin === target) {
      return ["OK PLAN mode=" + preference + " cost=0 minutes=0 fare=0 hops=0 path=" + origin];
    }
    const labels = new Map([[origin, [0, 0, 0, 0, 0, "", origin]]]);
    const settled = new Set();
    while (settled.size < labels.size) {
      const frontier = [...labels.keys()].filter((node) => !settled.has(node));
      let node = frontier[0];
      for (const candidate of frontier) {
        if (compareLabels(labels.get(candidate), labels.get(node)) < 0) node = candidate;
      }
      if (node === target) break;
      settled.add(node);
      const base = labels.get(node);
      for (const route of registry.routesFrom(node)) {
        const effective = effectiveMinutes(route);
        let primary = base[0];
        if (preference === "fast") primary += effective;
        else if (preference === "cheap") primary += route.fare;
        else primary += route.emission;
        const routePath = base[5] ? base[5] + "/" + route.id : route.id;
        const label = [
          primary, base[1] + effective, base[2] + route.fare,
          base[3] + route.emission, base[4] + 1, routePath, base[6] + "|" + route.to
        ];
        const known = labels.get(route.to);
        if (!known || compareLabels(label, known) < 0) labels.set(route.to, label);
      }
    }
    if (!labels.has(target)) throw new CityError("NO_ROUTE");
    const final = labels.get(target);
    const routeIds = final[5] ? final[5].split("/") : [];
    const stations = final[6].split("|");
    let tokenPath = stations[0];
    for (let index = 0; index < routeIds.length; index += 1) {
      tokenPath += "|" + routeIds[index] + "|" + stations[index + 1];
    }
    return ["OK PLAN mode=" + preference + " cost=" + final[0] + " minutes=" + final[1] +
      " fare=" + final[2] + " hops=" + final[4] + " path=" + tokenPath];
  }

  function rollback(params) {
    const steps = checkedInt(params.steps, 1, 200);
    registry.restore(journal.rollback(steps));
    return ["OK ROLLBACK steps=" + steps];
  }

  return { register, update, remove, plan, rollback };
}

module.exports = { createEngine, compareLabels };
