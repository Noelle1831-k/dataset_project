"use strict";

// State transitions with validation and inverse-operation capture.

const parser = require("./parser");

function parseRouteNumbers(minutesToken, fareToken, distToken) {
  const minutes = parser.parseInteger(minutesToken);
  if (minutes === null) {
    return { numbers: null, code: "BAD_INT" };
  }
  const fare = parser.parseInteger(fareToken);
  if (fare === null) {
    return { numbers: null, code: "BAD_INT" };
  }
  const dist = parser.parseInteger(distToken);
  if (dist === null) {
    return { numbers: null, code: "BAD_INT" };
  }
  if (!parser.intInRange(minutes, 1, parser.MAX_MINUTES)) {
    return { numbers: null, code: "RANGE" };
  }
  if (!parser.intInRange(fare, 0, parser.MAX_FARE)) {
    return { numbers: null, code: "RANGE" };
  }
  if (!parser.intInRange(dist, 0, parser.MAX_DIST)) {
    return { numbers: null, code: "RANGE" };
  }
  return { numbers: { minutes, fare, dist }, code: null };
}

function stopAdd(store, history, args) {
  if (args.length !== 2) {
    return "ARG_COUNT";
  }
  const stopId = args[0];
  if (!parser.validId(stopId)) {
    return "BAD_ID";
  }
  const zone = parser.parseInteger(args[1]);
  if (zone === null) {
    return "BAD_INT";
  }
  if (!parser.intInRange(zone, 1, 99)) {
    return "RANGE";
  }
  if (store.hasStop(stopId)) {
    return "DUP_STOP";
  }
  if (!store.addStop(stopId, zone)) {
    return "CAPACITY";
  }
  history.record("STOP_ADD", { id: stopId });
  return null;
}

function routeAdd(store, history, args) {
  if (args.length !== 6) {
    return "ARG_COUNT";
  }
  const routeId = args[0];
  const src = args[1];
  const dst = args[2];
  const ids = [routeId, src, dst];
  for (const token of ids) {
    if (!parser.validId(token)) {
      return "BAD_ID";
    }
  }
  const parsed = parseRouteNumbers(args[3], args[4], args[5]);
  if (parsed.code !== null) {
    return parsed.code;
  }
  if (!store.hasStop(src) || !store.hasStop(dst)) {
    return "NO_STOP";
  }
  if (src === dst) {
    return "SELF_LOOP";
  }
  if (store.hasRoute(routeId)) {
    return "DUP_ROUTE";
  }
  const route = { id: routeId, from: src, to: dst,
    minutes: parsed.numbers.minutes, fare: parsed.numbers.fare, dist: parsed.numbers.dist };
  if (!store.addRoute(route)) {
    return "CAPACITY";
  }
  history.record("ROUTE_ADD", { id: routeId });
  return null;
}

function routeUpd(store, history, args) {
  if (args.length !== 4) {
    return "ARG_COUNT";
  }
  const routeId = args[0];
  if (!parser.validId(routeId)) {
    return "BAD_ID";
  }
  const parsed = parseRouteNumbers(args[1], args[2], args[3]);
  if (parsed.code !== null) {
    return parsed.code;
  }
  const oldRoute = store.getRoute(routeId);
  if (oldRoute === null) {
    return "NO_ROUTE";
  }
  const updated = { id: oldRoute.id, from: oldRoute.from, to: oldRoute.to,
    minutes: parsed.numbers.minutes, fare: parsed.numbers.fare, dist: parsed.numbers.dist };
  store.addRoute(updated);
  history.record("ROUTE_UPD", { route: { ...oldRoute } });
  return null;
}

function routeDel(store, history, args) {
  if (args.length !== 1) {
    return "ARG_COUNT";
  }
  const routeId = args[0];
  if (!parser.validId(routeId)) {
    return "BAD_ID";
  }
  const oldRoute = store.getRoute(routeId);
  if (oldRoute === null) {
    return "NO_ROUTE";
  }
  store.removeRoute(routeId);
  history.record("ROUTE_DEL", { route: { ...oldRoute } });
  return null;
}

module.exports = { parseRouteNumbers, stopAdd, routeAdd, routeUpd, routeDel };
