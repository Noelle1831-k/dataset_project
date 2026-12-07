"use strict";

const { LIMITS, fieldName, modeCode, parseBounded, parseRouteArgs, validToken } = require("./parser");
const { computeScore } = require("./ranking");

function addRoute(store, history, args) {
  const [record, error] = parseRouteArgs(args);
  if (record === null) {
    return [false, "ERR " + error];
  }
  const rid = record.id;
  if (store.has(rid)) {
    return [false, "ERR DUP"];
  }
  history.remember("ADD " + rid, store);
  store.put(record);
  return [true, "OK ADD " + rid + " " + computeScore(record)];
}

function updateRoute(store, history, args) {
  if (args.length !== 3) {
    return [false, "ERR SYNTAX"];
  }
  const [rid, rawField, value] = args;
  if (!validToken(rid)) {
    return [false, "ERR ARG"];
  }
  const route = store.get(rid);
  if (route === undefined) {
    return [false, "ERR NOTFOUND"];
  }
  const field = fieldName(rawField);
  if (!field) {
    return [false, "ERR ARG"];
  }
  let normalized = value;
  if (field === "MODE") {
    if (modeCode(value) < 0) {
      return [false, "ERR MODE"];
    }
    normalized = value.toUpperCase();
  } else if (field === "ORIGIN" || field === "DEST") {
    if (!validToken(value)) {
      return [false, "ERR ARG"];
    }
  } else {
    const [ok, parsed, code] = parseBounded(value, LIMITS[field][0], LIMITS[field][1]);
    if (!ok) {
      return [false, "ERR " + code];
    }
    normalized = parsed;
  }
  const oldScore = computeScore(route);
  history.remember("UPD " + rid, store);
  if (field === "MODE") {
    route.mode = normalized;
  } else if (field === "ORIGIN") {
    route.origin = normalized;
  } else if (field === "DEST") {
    route.dest = normalized;
  } else if (field === "DIST") {
    route.dist = normalized;
  } else if (field === "MINUTES") {
    route.minutes = normalized;
  } else if (field === "COST") {
    route.cost = normalized;
  } else {
    route.traffic = normalized;
  }
  const newScore = computeScore(route);
  return [true, "OK UPD " + rid + " " + oldScore + " " + newScore];
}

function deleteRoute(store, history, args) {
  if (args.length !== 1) {
    return [false, "ERR SYNTAX"];
  }
  const rid = args[0];
  if (!validToken(rid)) {
    return [false, "ERR ARG"];
  }
  if (!store.has(rid)) {
    return [false, "ERR NOTFOUND"];
  }
  history.remember("DEL " + rid, store);
  store.remove(rid);
  return [true, "OK DEL " + rid];
}

module.exports = { addRoute, updateRoute, deleteRoute };
