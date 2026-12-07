"use strict";

const { decodeInt, decodeLabel } = require("./lexer");

const LIMITS = Object.freeze({
  fps: [1, 120],
  conf: [0, 10000],
  count: [0, 1000],
  dwell: [0, 600000],
  motion: [0, 1000],
});
const COUNT_SPIKE = 8;
const DWELL_LONG = 120000;
const STATUS = Object.freeze({
  OK: "OK",
  BAD_ARG: "BAD_ARG",
  NOT_FOUND: "NOT_FOUND",
  DUPLICATE: "DUPLICATE",
});

function createAggregate(cls) {
  return { cls, count: 0, dwell: 0, motion: 0 };
}

function createFeed(cam, zone, fps, conf) {
  return {
    cam,
    zone,
    fps,
    conf,
    windows: 0,
    rejected: 0,
    alerts: 0,
    count: 0,
    dwell: 0,
    motion: 0,
    aggs: new Map(),
  };
}

function aggregateFor(feed, cls) {
  let aggregate = feed.aggs.get(cls);
  if (aggregate === undefined) {
    aggregate = createAggregate(cls);
    feed.aggs.set(cls, aggregate);
  }
  return aggregate;
}

function totalsFor(feed, cls) {
  if (cls === undefined || cls === null) {
    return [feed.count, feed.dwell, feed.motion];
  }
  const aggregate = feed.aggs.get(cls);
  if (aggregate === undefined) {
    return [0, 0, 0];
  }
  return [aggregate.count, aggregate.dwell, aggregate.motion];
}

function buildFeed(camRaw, zoneRaw, fpsRaw, confRaw) {
  return createFeed(
    decodeLabel(camRaw, "cam"),
    decodeLabel(zoneRaw, "zone"),
    decodeInt(fpsRaw, LIMITS.fps[0], LIMITS.fps[1], "fps"),
    decodeInt(confRaw, LIMITS.conf[0], LIMITS.conf[1], "conf")
  );
}

function decodeWindow(clsRaw, confRaw, countRaw, dwellRaw, motionRaw) {
  return {
    cls: decodeLabel(clsRaw, "cls"),
    conf: decodeInt(confRaw, LIMITS.conf[0], LIMITS.conf[1], "conf"),
    count: decodeInt(countRaw, LIMITS.count[0], LIMITS.count[1], "count"),
    dwell: decodeInt(dwellRaw, LIMITS.dwell[0], LIMITS.dwell[1], "dwell"),
    motion: decodeInt(motionRaw, LIMITS.motion[0], LIMITS.motion[1], "motion"),
  };
}

module.exports = { LIMITS, COUNT_SPIKE, DWELL_LONG, STATUS, createAggregate, createFeed, aggregateFor, totalsFor, buildFeed, decodeWindow };
