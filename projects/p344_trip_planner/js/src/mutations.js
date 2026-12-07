"use strict";

const { FIELDS, LIMITS, parseRange, routeArgs, ID_LO, ID_HI } = require("./parser");
const { Route } = require("./store");

function addRoute(store, history, tokens) {
  const args = routeArgs(tokens);
  if (args === null) {
    return ["ERR ARG"];
  }
  if (store.get(args.rid) !== undefined) {
    return ["ERR DUP_ID"];
  }
  if (!store.hasCapacity()) {
    return ["ERR FULL"];
  }
  const route = new Route(args.rid, args.origin, args.dest, args.distance,
    args.minutes, args.cost, args.traffic);
  store.insert(route);
  history.record("ADD", null, route.copy());
  return ["OK ADD " + args.rid];
}

function updateRoute(store, history, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARG"];
  }
  const rid = parseRange(tokens[1], ID_LO, ID_HI);
  if (rid === null) {
    return ["ERR ARG"];
  }
  const field = tokens[2];
  if (!FIELDS.includes(field)) {
    return ["ERR FIELD"];
  }
  const pair = LIMITS[field];
  const value = parseRange(tokens[3], pair[0], pair[1]);
  if (value === null) {
    return ["ERR RANGE"];
  }
  const route = store.get(rid);
  if (route === undefined) {
    return ["ERR NOT_FOUND"];
  }
  const before = route.copy();
  route.setField(field, value);
  history.record("UPDATE", before, route.copy());
  return ["OK UPDATE " + rid];
}

function deleteRoute(store, history, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const rid = parseRange(tokens[1], ID_LO, ID_HI);
  if (rid === null) {
    return ["ERR ARG"];
  }
  const route = store.get(rid);
  if (route === undefined) {
    return ["ERR NOT_FOUND"];
  }
  const before = route.copy();
  store.remove(rid);
  history.record("DEL", before, null);
  return ["OK DEL " + rid];
}

module.exports = { addRoute, updateRoute, deleteRoute };
