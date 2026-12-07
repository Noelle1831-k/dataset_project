"use strict";

const HOUR_FACTORS = [
  55, 45, 40, 40, 50, 70, 100, 150, 180, 145, 110, 105,
  110, 115, 120, 135, 165, 175, 155, 120, 95, 80, 70, 60
];

function makeSegment(sid, corridor, lengthM, freeflowKph, capacityVph, volumeVph) {
  return {
    sid,
    corridor,
    lengthM,
    freeflowKph,
    capacityVph,
    volumeVph,
    status: "OPEN"
  };
}

function cloneSegment(segment) {
  return { ...segment };
}

function classify(ratioBps) {
  if (ratioBps < 6000) {
    return "FREE";
  }
  if (ratioBps < 9000) {
    return "LIGHT";
  }
  if (ratioBps < 11000) {
    return "MODERATE";
  }
  if (ratioBps < 14000) {
    return "HEAVY";
  }
  return "SEVERE";
}

function predict(segment, hour) {
  const demand = Math.floor(segment.volumeVph * HOUR_FACTORS[hour] / 100);
  const ratio = Math.floor(demand * 10000 / segment.capacityVph);
  let speed = segment.freeflowKph;
  if (demand > segment.capacityVph) {
    speed = Math.max(5, Math.floor(segment.freeflowKph * segment.capacityVph / demand));
  }
  const freeSec = Math.max(1, Math.floor(segment.lengthM * 3600
    / (segment.freeflowKph * 1000)));
  const travelSec = Math.max(1, Math.floor(segment.lengthM * 3600
    / (speed * 1000)));
  const delay = Math.max(0, travelSec - freeSec);
  const level = classify(ratio);
  return {
    speed,
    travel: travelSec,
    delay,
    demand,
    level,
    alert: level === "SEVERE" ? 1 : 0
  };
}

module.exports = { HOUR_FACTORS, makeSegment, cloneSegment, classify, predict };
