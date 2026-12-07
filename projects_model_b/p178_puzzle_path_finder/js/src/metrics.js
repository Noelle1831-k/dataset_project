"use strict";

const domain = require("./domain");

function distanceValues(reg) {
  const vals = [];
  for (const arrow of reg.state.arrows.values()) {
    vals.push(domain.manhattan(arrow.x, arrow.y, reg.state.goal[0], reg.state.goal[1]));
  }
  vals.sort((a, b) => a - b);
  return vals;
}

function computeMetrics(reg) {
  const vals = distanceValues(reg);
  let total = 0;
  const hist = [0, 0, 0, 0];
  for (const arrow of reg.state.arrows.values()) {
    total += domain.manhattan(arrow.x, arrow.y, reg.state.goal[0], reg.state.goal[1]);
    hist[arrow.dir] += 1;
  }
  const count = vals.length;
  if (count === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0, outliers: 0, hist };
  }
  const mean = Math.floor((total * 100) / count);
  let median = 0;
  if (count % 2 === 1) {
    median = vals[Math.floor(count / 2)];
  } else {
    median = Math.floor((vals[count / 2 - 1] + vals[count / 2]) / 2);
  }
  const p90 = vals[Math.min(count - 1, Math.floor((9 * count) / 10))];
  let outliers = 0;
  for (const value of vals) {
    if (value > 2 * median) {
      outliers += 1;
    }
  }
  return { count, mean, median, p90, outliers, hist };
}

function statsLine(reg) {
  const m = computeMetrics(reg);
  return `STATS arrows=${m.count} mean_x100=${m.mean} median=${m.median} p90=${m.p90} ` +
    `outliers=${m.outliers} up=${m.hist[0]} right=${m.hist[1]} down=${m.hist[2]} left=${m.hist[3]}`;
}

function gradeFor(score) {
  if (score >= 9500) {
    return "A";
  }
  if (score >= 8500) {
    return "B";
  }
  if (score >= 7000) {
    return "C";
  }
  if (score >= 5000) {
    return "D";
  }
  return "E";
}

function evalLine(reg) {
  const arrows = reg.arrowCount();
  const dist = domain.manhattan(reg.state.pos[0], reg.state.pos[1], reg.state.goal[0], reg.state.goal[1]);
  let score = 10000 - 300 * arrows - 50 * reg.state.ticks - 25 * dist;
  if (score < 0) {
    score = 0;
  }
  const optimal = domain.manhattan(reg.state.start[0], reg.state.start[1],
    reg.state.goal[0], reg.state.goal[1]);
  let efficiency = 0;
  if (reg.state.ticks > 0) {
    efficiency = Math.floor((optimal * 10000) / reg.state.ticks);
    if (efficiency > 10000) {
      efficiency = 10000;
    }
  }
  return `EVAL arrows=${arrows} ticks=${reg.state.ticks} dist=${dist} score=${score} ` +
    `grade=${gradeFor(score)} optimal=${optimal} efficiency=${efficiency}`;
}

function stateLine(reg) {
  if (!reg.state.active) {
    return "STATE active=0";
  }
  return `STATE size=${reg.state.size} pos=${reg.state.pos[0]},${reg.state.pos[1]} ` +
    `start=${reg.state.start[0]},${reg.state.start[1]} goal=${reg.state.goal[0]},${reg.state.goal[1]} ` +
    `arrows=${reg.arrowCount()} walls=${reg.wallCount()} ticks=${reg.state.ticks} ` +
    `steps=${reg.state.steps} status=${reg.state.status}`;
}

module.exports = { distanceValues, computeMetrics, statsLine, gradeFor, evalLine, stateLine };
