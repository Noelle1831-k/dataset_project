"use strict";

const parser = require("./parser");
const history = require("./history");

const MAX_BUDGET = 1000000000;
const MAX_COST = 1000000000;
const MAX_CAP = 100000;
const MAX_DEMAND = 100000;
const MAX_TIMING = 100000;

function cmdInit(city, tokens) {
  if (!parser.hasArity(tokens, 1)) {
    return ["ERR ARG"];
  }
  const budget = parser.parseRange(tokens[1], 0, MAX_BUDGET);
  if (budget === null) {
    return ["ERR ARG"];
  }
  if (city.initialized) {
    return ["ERR STATE"];
  }
  city.reset(budget);
  return ["OK " + budget];
}

function cmdAdd(city, tokens, recorder) {
  if (!parser.hasArity(tokens, 6)) {
    return ["ERR ARG"];
  }
  const roadId = tokens[1];
  const src = tokens[2];
  const dst = tokens[3];
  if (!parser.isName(roadId) || !parser.isName(src)) {
    return ["ERR ARG"];
  }
  if (!parser.isName(dst) || src === dst) {
    return ["ERR ARG"];
  }
  const cap = parser.parseRange(tokens[4], 1, MAX_CAP);
  const demand = parser.parseRange(tokens[5], 0, MAX_DEMAND);
  const cost = parser.parseRange(tokens[6], 0, MAX_COST);
  if (cap === null || demand === null || cost === null) {
    return ["ERR ARG"];
  }
  if (city.roadIndex(roadId) >= 0) {
    return ["ERR DUP"];
  }
  if (cost > city.budget) {
    return ["ERR BUDGET"];
  }
  const road = city.flushRoad();
  road.id = roadId;
  road.src = src;
  road.dst = dst;
  road.cap = cap;
  road.demand = demand;
  road.cost = cost;
  city.addRoad(road);
  city.budget -= cost;
  recorder.recordAdd(roadId, cost);
  return ["OK " + roadId + " " + city.budget];
}

function cmdDrop(city, tokens, recorder) {
  if (!parser.hasArity(tokens, 1)) {
    return ["ERR ARG"];
  }
  const roadId = tokens[1];
  if (!parser.isName(roadId)) {
    return ["ERR ARG"];
  }
  const index = city.roadIndex(roadId);
  if (index < 0) {
    return ["ERR NOENT"];
  }
  const road = city.roads[index];
  const refund = parser.floorDiv(road.cost, 2);
  city.dropRoad(index);
  city.budget += refund;
  recorder.recordDrop(road, index, refund);
  return ["OK " + roadId + " " + refund + " " + city.budget];
}

function cmdSignal(city, tokens, recorder) {
  if (!parser.hasArity(tokens, 3)) {
    return ["ERR ARG"];
  }
  const node = tokens[1];
  if (!parser.isName(node)) {
    return ["ERR ARG"];
  }
  const green = parser.parseRange(tokens[2], 1, MAX_TIMING);
  const cycle = parser.parseRange(tokens[3], 1, MAX_TIMING);
  if (green === null || cycle === null || green > cycle) {
    return ["ERR ARG"];
  }
  const previous = city.signal(node);
  if (previous === null) {
    recorder.recordSignal(node, null);
  } else {
    recorder.recordSignal(node, { green: previous.green, cycle: previous.cycle });
  }
  city.setSignal(node, green, cycle);
  return ["OK " + node + " " + green + " " + cycle];
}

function cmdStep(city, tokens, recorder) {
  if (!parser.hasArity(tokens, 1)) {
    return ["ERR ARG"];
  }
  const ticks = parser.parseInteger(tokens[1]);
  if (ticks === null) {
    return ["ERR ARG"];
  }
  if (ticks < 1 || ticks > 1000) {
    return ["ERR RANGE"];
  }
  const before = city.moved;
  const snap = history.snapshotStep(city, before);
  for (let round = 0; round < ticks; round += 1) {
    city.tick += 1;
    for (const road of city.roads) {
      const signal = city.signal(road.src);
      let opened = true;
      if (signal !== null) {
        opened = city.tick % signal.cycle < signal.green;
      }
      const avail = road.queue + road.demand;
      const flow = opened ? Math.min(road.cap, avail) : 0;
      road.queue = avail - flow;
      road.flow = flow;
      road.moved += flow;
      city.arrived += road.demand;
      city.moved += flow;
      city.delay += road.queue;
    }
    city.recordPeak();
  }
  recorder.recordStep(snap);
  return ["STEP " + city.tick + " " + (city.moved - before) + " " +
    city.totalQueued()];
}

module.exports = { cmdInit, cmdAdd, cmdDrop, cmdSignal, cmdStep };
