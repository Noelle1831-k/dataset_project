"use strict";
const CAPACITY_PER_LANE = 1800;
const MAX_CONGESTION_BPS = 20000;
const ALERT_BPS = 7500;

function buildRoad(fields) {
  const road = {
    roadId: fields.roadId, source: fields.source, target: fields.target,
    distance: fields.distance, base: fields.base, lanes: fields.lanes,
    flow: fields.flow || 0, accidents: fields.accidents || 0, closed: Boolean(fields.closed),
  };
  if (road.distance <= 0 || road.base <= 0 || road.lanes <= 0) throw new Error("ARG");
  if (road.flow < 0 || road.accidents < 0) throw new Error("ARG");
  return road;
}

function cloneRoad(road) {
  return buildRoad({ ...road, closed: road.closed });
}

function congestionBps(road) {
  const raw = Math.floor(road.flow * 10000 / (road.lanes * CAPACITY_PER_LANE));
  return Math.min(raw, MAX_CONGESTION_BPS);
}

function travelMinutes(road) {
  return road.base + Math.floor(road.base * congestionBps(road) / 10000) + road.accidents * 8;
}

function roadStatus(road) {
  return road.closed ? "closed" : "open";
}

function alertLevel(road) {
  return congestionBps(road) >= ALERT_BPS ? "HIGH" : "LOW";
}

module.exports = { CAPACITY_PER_LANE, MAX_CONGESTION_BPS, ALERT_BPS,
  buildRoad, cloneRoad, congestionBps, travelMinutes, roadStatus, alertLevel };
