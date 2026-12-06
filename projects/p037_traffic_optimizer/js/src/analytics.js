"use strict";

function cmdStats(store, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  let roads = 0;
  let totalDistance = 0;
  let totalCongestion = 0;
  let maxCongestion = 0;
  let accidentRoads = 0;
  let totalAccidents = 0;
  for (let i = 0; i < store.roads.length; i += 1) {
    const road = store.roads[i];
    if (!road.active) {
      continue;
    }
    roads += 1;
    totalDistance += road.distance;
    totalCongestion += road.congestion;
    totalAccidents += road.accidents;
    if (road.congestion > maxCongestion) {
      maxCongestion = road.congestion;
    }
    if (road.accidents > 0) {
      accidentRoads += 1;
    }
  }
  let average = 0;
  if (roads > 0) {
    average = Math.floor((totalCongestion * 10000) / roads);
  }
  return (
    "STATS " +
    String(roads) +
    " " +
    String(totalDistance) +
    " " +
    String(average) +
    " " +
    String(maxCongestion) +
    " " +
    String(accidentRoads) +
    " " +
    String(totalAccidents)
  );
}

module.exports = { cmdStats };
