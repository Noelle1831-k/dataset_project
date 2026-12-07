"use strict";
const lexer = require("./lexer");

const ROAD_FIELDS = ["distance", "traffic", "quality"];
const BOUNDS = {
  distance: [1, 100000],
  traffic: [0, 100],
  quality: [0, 100],
};
const MODES = ["distance", "time", "quality"];
const RANK_MODES = ["quality", "speed", "efficiency"];

function roadIsValid(road) {
  if (!(lexer.validName(road.id) && lexer.validName(road.from)
        && lexer.validName(road.to))) return false;
  for (const field of ROAD_FIELDS) {
    const [low, high] = BOUNDS[field];
    if (road[field] < low || road[field] > high) return false;
  }
  return true;
}

function createRoad(id, from, to, distance, traffic, quality) {
  const road = { id, from, to, distance, traffic, quality };
  return roadIsValid(road) ? road : null;
}

function cloneRoad(road) {
  return createRoad(road.id, road.from, road.to, road.distance,
    road.traffic, road.quality);
}

function renderRoad(road) {
  return `${road.id} ${road.from} ${road.to} ${road.distance} `
    + `${road.traffic} ${road.quality}`;
}

module.exports = {
  ROAD_FIELDS, BOUNDS, MODES, RANK_MODES,
  roadIsValid, createRoad, cloneRoad, renderRoad,
};
