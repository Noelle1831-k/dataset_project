"use strict";

const { exactArgs, parseInteger, validId } = require("./parser");
const { getRoad, makeRoad, removeRoad, storeRoad } = require("./store");
const { record } = require("./history");

function commandRoad(state, args) {
  if (!exactArgs(args, 5)) {
    return ["ERR ARGS"];
  }
  const [roadId, left, right, lengthText, qualityText] = args;
  if (!validId(roadId) || !validId(left) || !validId(right)) {
    return ["ERR ID"];
  }
  const length = parseInteger(lengthText);
  const quality = parseInteger(qualityText);
  if (length === null || quality === null) {
    return ["ERR NUM"];
  }
  if (length < 1 || length > 100000 || quality < 0 || quality > 10000) {
    return ["ERR RANGE"];
  }
  if (left === right) {
    return ["ERR SELF"];
  }
  if (getRoad(state, roadId) !== undefined) {
    return ["ERR DUP"];
  }
  record(state, "ROAD", roadId, null);
  storeRoad(state, makeRoad(roadId, left, right, length, quality));
  return ["OK ROAD " + roadId];
}

function commandFlow(state, args) {
  if (!exactArgs(args, 2)) {
    return ["ERR ARGS"];
  }
  const [roadId, flowText] = args;
  if (!validId(roadId)) {
    return ["ERR ID"];
  }
  const flow = parseInteger(flowText);
  if (flow === null) {
    return ["ERR NUM"];
  }
  if (flow < 0 || flow > 100000) {
    return ["ERR RANGE"];
  }
  const road = getRoad(state, roadId);
  if (road === undefined) {
    return ["ERR NOTFOUND"];
  }
  record(state, "FLOW", roadId, road);
  road.flow = flow;
  return ["OK FLOW " + roadId + " " + String(flow)];
}

function commandAccident(state, args) {
  if (!exactArgs(args, 2)) {
    return ["ERR ARGS"];
  }
  const [roadId, severityText] = args;
  if (!validId(roadId)) {
    return ["ERR ID"];
  }
  const severity = parseInteger(severityText);
  if (severity === null) {
    return ["ERR NUM"];
  }
  if (severity < 0 || severity > 5) {
    return ["ERR RANGE"];
  }
  const road = getRoad(state, roadId);
  if (road === undefined) {
    return ["ERR NOTFOUND"];
  }
  record(state, "ACCIDENT", roadId, road);
  road.accident = severity;
  return ["OK ACCIDENT " + roadId + " " + String(severity)];
}

function commandQuality(state, args) {
  if (!exactArgs(args, 2)) {
    return ["ERR ARGS"];
  }
  const [roadId, qualityText] = args;
  if (!validId(roadId)) {
    return ["ERR ID"];
  }
  const quality = parseInteger(qualityText);
  if (quality === null) {
    return ["ERR NUM"];
  }
  if (quality < 0 || quality > 10000) {
    return ["ERR RANGE"];
  }
  const road = getRoad(state, roadId);
  if (road === undefined) {
    return ["ERR NOTFOUND"];
  }
  record(state, "QUALITY", roadId, road);
  road.quality = quality;
  return ["OK QUALITY " + roadId + " " + String(quality)];
}

function commandDel(state, args) {
  if (!exactArgs(args, 1)) {
    return ["ERR ARGS"];
  }
  const roadId = args[0];
  if (!validId(roadId)) {
    return ["ERR ID"];
  }
  const road = getRoad(state, roadId);
  if (road === undefined) {
    return ["ERR NOTFOUND"];
  }
  record(state, "DEL", roadId, road);
  removeRoad(state, roadId);
  return ["OK DEL " + roadId];
}

module.exports = {
  commandRoad,
  commandFlow,
  commandAccident,
  commandQuality,
  commandDel,
};
