"use strict";

const lexer = require("./lexer");
const metrics = require("./metrics");

const SORT_KEYS = ["score", "time", "dist"];

function eligible(cars) {
  const kept = [];
  for (const car of cars) {
    if (car.moves > 0) {
      kept.push(car);
    }
  }
  return kept;
}

function orderCars(cars, session, sortKey) {
  const rows = cars.slice();
  if (sortKey === "time") {
    rows.sort((left, right) => {
      if (left.ticks !== right.ticks) {
        return left.ticks - right.ticks;
      }
      if (left.dist !== right.dist) {
        return right.dist - left.dist;
      }
      return left.cid < right.cid ? -1 : (left.cid > right.cid ? 1 : 0);
    });
  } else if (sortKey === "dist") {
    rows.sort((left, right) => {
      if (left.dist !== right.dist) {
        return right.dist - left.dist;
      }
      const delta = metrics.scoreOf(right, session) - metrics.scoreOf(left, session);
      if (delta !== 0) {
        return delta;
      }
      return left.cid < right.cid ? -1 : (left.cid > right.cid ? 1 : 0);
    });
  } else {
    rows.sort((left, right) => {
      const delta = metrics.scoreOf(right, session) - metrics.scoreOf(left, session);
      if (delta !== 0) {
        return delta;
      }
      if (left.ticks !== right.ticks) {
        return left.ticks - right.ticks;
      }
      return left.cid < right.cid ? -1 : (left.cid > right.cid ? 1 : 0);
    });
  }
  return rows;
}

function evaluateLeaderboard(engine, fields) {
  lexer.rejectUnknown(fields, ["k", "sort"]);
  const topK = lexer.decodeInt(fields, "k", 1, 50, 10);
  const sortKey = lexer.decodeChoice(fields, "sort", SORT_KEYS, "score");
  if (!engine.registry.hasSession()) {
    throw new lexer.Fault("STATE");
  }
  const pool = eligible(engine.registry.movedCars());
  if (pool.length === 0) {
    throw new lexer.Fault("EMPTY");
  }
  const session = engine.registry.getSession();
  const ordered = orderCars(pool, session, sortKey);
  const shown = ordered.slice(0, topK);
  const scores = pool.map((car) => metrics.scoreOf(car, session));
  const lines = ["OK LEADERBOARD count=" + String(pool.length) +
    " shown=" + String(shown.length) +
    " median=" + String(metrics.medianInt(scores)) +
    " p90=" + String(metrics.percentileInt(scores, 90)) +
    " sort=" + sortKey];
  let position = 1;
  while (position <= shown.length) {
    const car = shown[position - 1];
    lines.push(metrics.rowLine(position, car, metrics.scoreOf(car, session)));
    position += 1;
  }
  return lines;
}

module.exports = { SORT_KEYS, eligible, orderCars, evaluateLeaderboard };
