"use strict";

const STATUS_OPEN = 0;
const STATUS_CLOSED = 1;
const INCIDENT_PENALTY_BPS = 900;
const CONGESTION_CAP_BPS = 10000;

const DEMAND_FACTORS = [
  6200, 5600, 5200, 5400, 6100, 7200, 8500, 9600,
  10400, 10100, 9300, 9000, 9200, 9500, 9800, 10300,
  11000, 11800, 12200, 11400, 9800, 8500, 7600, 6900,
];

function createSegment(sid, origin, dest, lengthM, speedKph, capacityVph,
                        volumeVph, incidents, status, seq) {
  return {
    sid, origin, dest, lengthM, speedKph, capacityVph,
    volumeVph, incidents, status, seq,
  };
}

function statusName(status) {
  return status === STATUS_CLOSED ? "closed" : "open";
}

function baseTimeSec(segment) {
  return Math.floor((segment.lengthM * 3600) / (segment.speedKph * 1000));
}

function demandVolume(segment, horizon) {
  return Math.floor((segment.volumeVph * DEMAND_FACTORS[horizon - 1]) / 10000);
}

function congestionBps(segment, horizon) {
  if (segment.status === STATUS_CLOSED) {
    return CONGESTION_CAP_BPS;
  }
  const predicted = demandVolume(segment, horizon);
  let pressure = Math.floor((predicted * 10000) / segment.capacityVph);
  pressure += segment.incidents * INCIDENT_PENALTY_BPS;
  return Math.min(CONGESTION_CAP_BPS, pressure);
}

function delaySec(segment, horizon) {
  const base = baseTimeSec(segment);
  return base + Math.floor((base * congestionBps(segment, horizon)) / 10000);
}

function levelName(value) {
  if (value >= 8500) {
    return "severe";
  }
  if (value >= 6500) {
    return "heavy";
  }
  if (value >= 4000) {
    return "moderate";
  }
  return "free";
}

function invariant(segment) {
  return segment.lengthM >= 1 && segment.lengthM <= 200000 &&
    segment.speedKph >= 1 && segment.speedKph <= 200 &&
    segment.capacityVph >= 1 && segment.capacityVph <= 100000 &&
    segment.volumeVph >= 0 && segment.volumeVph <= 100000 &&
    segment.incidents >= 0 && segment.incidents <= 10 &&
    (segment.status === STATUS_OPEN || segment.status === STATUS_CLOSED);
}

module.exports = {
  STATUS_OPEN,
  STATUS_CLOSED,
  INCIDENT_PENALTY_BPS,
  CONGESTION_CAP_BPS,
  DEMAND_FACTORS,
  createSegment,
  statusName,
  baseTimeSec,
  demandVolume,
  congestionBps,
  delaySec,
  levelName,
  invariant,
};
