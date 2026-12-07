"use strict";

const lexer = require("./lexer");

const GRADE_EXEMPLARY = 9000;
const GRADE_PROFICIENT = 7000;
const GRADE_PASS = 5000;

function gradeFor(bp) {
  if (bp >= GRADE_EXEMPLARY) {
    return "EXEMPLARY";
  }
  if (bp >= GRADE_PROFICIENT) {
    return "PROFICIENT";
  }
  if (bp >= GRADE_PASS) {
    return "PASS";
  }
  return "REMEDIAL";
}

function medianOf(sortedValues) {
  const count = sortedValues.length;
  const mid = Math.floor(count / 2);
  if (count % 2 === 1) {
    return sortedValues[mid];
  }
  return Math.floor((sortedValues[mid - 1] + sortedValues[mid]) / 2);
}

function computeStats(bodies) {
  const count = bodies.length;
  const stats = { count: count, avgHazard: 0, medianOrbit: 0, p90Hazard: 0, kindCounts: {} };
  for (let i = 0; i < lexer.KINDS.length; i += 1) {
    stats.kindCounts[lexer.KINDS[i]] = 0;
  }
  if (count === 0) {
    return stats;
  }
  let total = 0;
  for (let i = 0; i < bodies.length; i += 1) {
    total += bodies[i].hazard;
    stats.kindCounts[bodies[i].kind] += 1;
  }
  stats.avgHazard = Math.floor(total / count);
  const orbits = bodies.map((body) => body.orbit).sort((a, b) => a - b);
  stats.medianOrbit = medianOf(orbits);
  const hazards = bodies.map((body) => body.hazard).sort((a, b) => a - b);
  const rank = Math.floor((9 * count + 9) / 10);
  stats.p90Hazard = hazards[rank - 1];
  return stats;
}

function renderReport(registry) {
  const bodies = registry.values();
  const stats = computeStats(bodies);
  const parts = ["REPORT", String(stats.count)];
  for (let i = 0; i < lexer.KINDS.length; i += 1) {
    parts.push(String(stats.kindCounts[lexer.KINDS[i]]));
  }
  parts.push(String(stats.avgHazard));
  parts.push(String(stats.medianOrbit));
  parts.push(String(stats.p90Hazard));
  return parts.join(" ");
}

module.exports = { gradeFor, computeStats, renderReport };
