"use strict";

const CLASSES = ["stock", "muscle", "tuner"];
const ROUTES = ["city", "highway", "alley"];
const STATS = ["speed", "handling", "nitro"];

function createRacer({ rid, crew, klass, speed, handling, nitro }) {
  return {
    rid, crew, klass, speed, handling, nitro,
    runs: 0, total: 0, best: 0, busts: 0, lastScore: 0, version: 0,
  };
}

function snapshotRacer(racer) {
  return {
    rid: racer.rid, crew: racer.crew, klass: racer.klass,
    speed: racer.speed, handling: racer.handling, nitro: racer.nitro,
    runs: racer.runs, total: racer.total, best: racer.best,
    busts: racer.busts, lastScore: racer.lastScore, version: racer.version,
  };
}

function racerFromSnapshot(state) {
  return {
    rid: state.rid, crew: state.crew, klass: state.klass,
    speed: state.speed, handling: state.handling, nitro: state.nitro,
    runs: state.runs, total: state.total, best: state.best,
    busts: state.busts, lastScore: state.lastScore, version: state.version,
  };
}

function clampStat(value) {
  if (value < 0) return 0;
  if (value > 100) return 100;
  return value;
}

function getStat(racer, stat) {
  if (stat === "speed") return racer.speed;
  if (stat === "handling") return racer.handling;
  return racer.nitro;
}

function setStat(racer, stat, value) {
  if (stat === "speed") racer.speed = value;
  else if (stat === "handling") racer.handling = value;
  else racer.nitro = value;
  racer.version += 1;
}

function invariantsHold(racer) {
  if (!CLASSES.includes(racer.klass)) return false;
  if (racer.runs < 0 || racer.total < 0 || racer.busts < 0) return false;
  return [racer.speed, racer.handling, racer.nitro].every((v) => v >= 0 && v <= 100);
}

module.exports = {
  CLASSES, ROUTES, STATS, createRacer, snapshotRacer, racerFromSnapshot,
  clampStat, getStat, setStat, invariantsHold,
};
