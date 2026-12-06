"use strict";

const { argumentCount, inRange, parseInts } = require("./parser");
const { MAX_NODE, MAX_ROADS, makeRoad } = require("./store");

function validateAdd(args) {
  if (!argumentCount(args, 7)) {
    return { values: null, error: "ERR ARGS" };
  }
  const values = parseInts(args);
  if (values === null) {
    return { values: null, error: "ERR ARGS" };
  }
  const roadId = values[0];
  const src = values[1];
  const dst = values[2];
  const distance = values[3];
  const speed = values[4];
  const congestion = values[5];
  const accidents = values[6];
  const valid =
    inRange(roadId, 1, 100000) &&
    inRange(src, 1, MAX_NODE) &&
    inRange(dst, 1, MAX_NODE) &&
    inRange(distance, 1, 1000000) &&
    inRange(speed, 1, 1000) &&
    inRange(congestion, 0, 10) &&
    inRange(accidents, 0, 20);
  if (!valid) {
    return { values: null, error: "ERR RANGE" };
  }
  return { values: values, error: null };
}

function cmdAdd(store, history, args) {
  const checked = validateAdd(args);
  if (checked.error !== null) {
    return checked.error;
  }
  const roadId = checked.values[0];
  if (store.find(roadId) !== null) {
    return "ERR DUP";
  }
  if (store.roads.length >= MAX_ROADS) {
    return "ERR LIMIT";
  }
  const road = makeRoad(
    roadId,
    checked.values[1],
    checked.values[2],
    checked.values[3],
    checked.values[4],
    checked.values[5],
    checked.values[6]
  );
  store.add(road);
  history.recordAdd(road);
  return "OK ADD " + String(roadId);
}

function cmdUpdate(store, history, args) {
  if (!argumentCount(args, 3)) {
    return "ERR ARGS";
  }
  const values = parseInts(args);
  if (values === null) {
    return "ERR ARGS";
  }
  if (!inRange(values[0], 1, 100000)) {
    return "ERR RANGE";
  }
  if (!inRange(values[1], 0, 10) || !inRange(values[2], 0, 20)) {
    return "ERR RANGE";
  }
  const road = store.find(values[0]);
  if (road === null) {
    return "ERR NOTFOUND";
  }
  history.recordUpdate(road, road.congestion, road.accidents);
  road.congestion = values[1];
  road.accidents = values[2];
  return "OK UPDATE " + String(values[0]);
}

function cmdDel(store, history, args) {
  if (!argumentCount(args, 1)) {
    return "ERR ARGS";
  }
  const values = parseInts(args);
  if (values === null) {
    return "ERR ARGS";
  }
  if (!inRange(values[0], 1, 100000)) {
    return "ERR RANGE";
  }
  const road = store.find(values[0]);
  if (road === null) {
    return "ERR NOTFOUND";
  }
  history.recordDelete(road);
  store.deactivate(road);
  return "OK DEL " + String(values[0]);
}

function applyUndo(store, history) {
  const action = history.undo(store);
  if (action === null) {
    return "ERR EMPTY";
  }
  return "OK UNDO " + action;
}

module.exports = { cmdAdd, cmdUpdate, cmdDel, applyUndo };
