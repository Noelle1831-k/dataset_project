"use strict";

const parser = require("./parser");
const model = require("./store");

function addRoute(state, history, args) {
  if (args.length !== 7) {
    return "ERR ARG";
  }
  const rid = args[0];
  const mode = parser.parseMode(args[1]);
  const src = args[2].toUpperCase();
  const dst = args[3].toUpperCase();
  if (!parser.isIdent(rid) || !parser.isCode(src) || !parser.isCode(dst)) {
    return "ERR ARG";
  }
  if (src === dst) {
    return "ERR ARG";
  }
  if (mode === null) {
    return "ERR MODE";
  }
  const dist = parser.parseBounded(args[4], model.MIN_DIST, model.MAX_DIST);
  const dur = parser.parseBounded(args[5], model.MIN_DUR, model.MAX_DUR);
  const cost = parser.parseBounded(args[6], model.MIN_COST, model.MAX_COST);
  if (dist.status === 1 || dur.status === 1 || cost.status === 1) {
    return "ERR ARG";
  }
  if (dist.status === 2 || dur.status === 2 || cost.status === 2) {
    return "ERR RANGE";
  }
  if (state.has(rid)) {
    return "ERR DUP";
  }
  const route = new model.Route(rid, mode, src, dst, dist.value, dur.value,
    cost.value, state.nextStamp());
  state.put(route);
  history.push({ kind: "ADD", rid: rid, route: null, prev: null });
  return "OK ADD " + rid;
}

function updateRoute(state, history, args) {
  if (args.length !== 4) {
    return "ERR ARG";
  }
  const rid = args[0];
  if (!parser.isIdent(rid)) {
    return "ERR ARG";
  }
  const dist = parser.parseBounded(args[1], model.MIN_DIST, model.MAX_DIST);
  const dur = parser.parseBounded(args[2], model.MIN_DUR, model.MAX_DUR);
  const cost = parser.parseBounded(args[3], model.MIN_COST, model.MAX_COST);
  if (dist.status === 1 || dur.status === 1 || cost.status === 1) {
    return "ERR ARG";
  }
  if (dist.status === 2 || dur.status === 2 || cost.status === 2) {
    return "ERR RANGE";
  }
  const route = state.get(rid);
  if (route === null) {
    return "ERR NOENT";
  }
  history.push({ kind: "UPD", rid: rid, prev: [route.dist, route.dur, route.cost] });
  route.applyMetrics(dist.value, dur.value, cost.value);
  state.invalidate();
  return "OK UPD " + rid + " " + String(dist.value) + " " + String(dur.value) + " " + String(cost.value);
}

function deleteRoute(state, history, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const rid = args[0];
  if (!parser.isIdent(rid)) {
    return "ERR ARG";
  }
  const route = state.get(rid);
  if (route === null) {
    return "ERR NOENT";
  }
  history.push({ kind: "DEL", rid: rid, route: route.clone() });
  state.drop(rid);
  return "OK DEL " + rid;
}

module.exports = { addRoute, updateRoute, deleteRoute };
