"use strict";

const parser = require("./parser");

const GRADE_A = 9500;
const GRADE_B = 8500;
const GRADE_C = 7000;
const GRADE_D = 5000;

function medianQueue(city) {
  const waiting = city.roads.map((road) => road.queue);
  if (waiting.length === 0) {
    return 0;
  }
  waiting.sort((left, right) => left - right);
  const middle = Math.floor(waiting.length / 2);
  if (waiting.length % 2 === 1) {
    return waiting[middle];
  }
  return parser.floorDiv(waiting[middle - 1] + waiting[middle], 2);
}

function gradeFor(serviceBp) {
  if (serviceBp >= GRADE_A) {
    return "A";
  } else if (serviceBp >= GRADE_B) {
    return "B";
  } else if (serviceBp >= GRADE_C) {
    return "C";
  } else if (serviceBp >= GRADE_D) {
    return "D";
  }
  return "F";
}

function serviceRatio(city) {
  if (city.arrived === 0) {
    return 10000;
  }
  return parser.floorDiv(city.moved * 10000, city.arrived);
}

function cmdStats(city, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  const queued = city.totalQueued();
  const roads = city.roads.length;
  const mean = roads > 0 ? parser.floorDiv(queued, roads) : 0;
  const ratio = serviceRatio(city);
  const line = "STATS " + city.tick + " " + roads + " " + city.arrived + " " +
    city.moved + " " + city.delay + " " + queued + " " + city.peak + " " +
    mean + " " + medianQueue(city) + " " + ratio + " " + gradeFor(ratio);
  return [line];
}

module.exports = { GRADE_A, GRADE_B, GRADE_C, GRADE_D, medianQueue, gradeFor,
  serviceRatio, cmdStats };
