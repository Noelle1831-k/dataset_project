"use strict";

const { ParseError, parseId } = require("./parser");
const store = require("./store");

function collectMetrics(env) {
  let totalMass = 0;
  let totalEnergy = 0;
  let momentumX = 0;
  let momentumY = 0;
  let totalSpeed2 = 0;
  let count = 0;
  let maxX = 0;
  let minY = 0;
  for (const body of env.bodies.values()) {
    const speed2 = body.speed2();
    totalMass += body.mass;
    totalEnergy += body.mass * speed2;
    momentumX += body.mass * body.vx;
    momentumY += body.mass * body.vy;
    totalSpeed2 += speed2;
    if (count === 0 || body.x > maxX) {
      maxX = body.x;
    }
    if (count === 0 || body.y < minY) {
      minY = body.y;
    }
    count += 1;
  }
  const average = count > 0 ? Math.floor(totalSpeed2 / count) : 0;
  return {
    count: count,
    totalMass: totalMass,
    totalEnergy: totalEnergy,
    momentumX: momentumX,
    momentumY: momentumY,
    average: average,
    maxX: maxX,
    minY: minY
  };
}

function handleStats(tokens, environments) {
  if (tokens.length !== 1) {
    throw new ParseError("SYNTAX");
  }
  const env = store.getEnvironment(environments, parseId(tokens[0]));
  if (env === undefined) {
    throw new ParseError("NO_ENV");
  }
  const metrics = collectMetrics(env);
  return "STATS " + env.envId + " " + metrics.count + " " + metrics.totalMass +
    " " + metrics.totalEnergy + " " + metrics.momentumX + " " +
    metrics.momentumY + " " + metrics.average + " " + metrics.maxX + " " +
    metrics.minY + " " + env.tick;
}

module.exports = { collectMetrics, handleStats };
