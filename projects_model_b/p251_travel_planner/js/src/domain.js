"use strict";
// Trip entity, canonical mode tables and the integer cost/time/score model.

const MODES = ["car", "rail", "bus", "air"];
const RATE_CENTS = { car: 90, rail: 55, bus: 35, air: 120 };
const FEE_CENTS = { car: 200, rail: 300, bus: 100, air: 1500 };
const PACE_CENTI = { car: 120, rail: 45, bus: 160, air: 15 };
const FIXED_MIN = { car: 10, rail: 25, bus: 15, air: 90 };
const COMFORT_BP = { car: 6000, rail: 9000, bus: 5000, air: 7000 };
const TRAFFIC_MODES = ["car", "bus"];
const MAX_DISTANCE = 20000;
const MAX_BUDGET = 10000000;
const MAX_PRIORITY = 100;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function jamPercent(distance) {
  return (distance * 7 + 11) % 25;
}

function computeCost(mode, distance) {
  const base = distance * RATE_CENTS[mode] + FEE_CENTS[mode];
  if (TRAFFIC_MODES.includes(mode)) return base + Math.floor(base * jamPercent(distance) / 100);
  return base;
}

function computeMinutes(mode, distance) {
  const base = Math.floor(distance * PACE_CENTI[mode] / 100) + FIXED_MIN[mode];
  if (TRAFFIC_MODES.includes(mode)) return base + Math.floor(base * jamPercent(distance) / 100);
  return base;
}

function computeScore(route, cost, minutes) {
  const costTerm = route.budget > 0 ? Math.min(450, Math.floor(cost * 450 / route.budget)) : 0;
  const timeTerm = Math.min(300, Math.floor(minutes / 4));
  const comfortTerm = Math.floor((10000 - COMFORT_BP[route.mode]) / 40);
  const prefTerm = Math.floor(route.priority / 5) - 10;
  let score = 1000 - costTerm - timeTerm - comfortTerm + prefTerm;
  if (score < 0) score = 0;
  if (score > 1000) score = 1000;
  return score;
}

function refresh(route) {
  route.cost = computeCost(route.mode, route.distance);
  route.minutes = computeMinutes(route.mode, route.distance);
  route.score = computeScore(route, route.cost, route.minutes);
  route.over = route.budget > 0 && route.cost > route.budget ? 1 : 0;
  return route;
}

function checkRange(name, value, high) {
  if (value < 0 || value > high) throw new DomainError("RANGE");
  return value;
}

function buildRoute(rid, origin, dest, mode, distance, budget, priority) {
  if (!MODES.includes(mode)) throw new DomainError("RANGE");
  if (origin === dest) throw new DomainError("RANGE");
  checkRange("distance", distance, MAX_DISTANCE);
  checkRange("budget", budget, MAX_BUDGET);
  checkRange("priority", priority, MAX_PRIORITY);
  const route = {
    rid, origin, dest, mode, distance, budget, priority,
    cost: 0, minutes: 0, score: 0, over: 0,
  };
  return refresh(route);
}

function copyOf(route) {
  return {
    rid: route.rid, origin: route.origin, dest: route.dest, mode: route.mode,
    distance: route.distance, budget: route.budget, priority: route.priority,
    cost: route.cost, minutes: route.minutes, score: route.score, over: route.over,
  };
}

function describe(route) {
  return "id=" + route.rid + " mode=" + route.mode + " cost=" + route.cost +
    " time=" + route.minutes + " score=" + route.score + " over=" + route.over;
}

module.exports = {
  DomainError, MODES, MAX_DISTANCE, MAX_BUDGET, MAX_PRIORITY,
  jamPercent, computeCost, computeMinutes, computeScore, refresh,
  buildRoute, copyOf, describe,
};
