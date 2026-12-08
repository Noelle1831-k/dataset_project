// Racing constants, racer entity factory, and invariant checks.
const VEHICLES = {
  BOLT: [8, 1, -2],
  COMET: [2, 6, 1],
  TITAN: [-2, 1, 9],
};
const SETUPS = {
  BALANCED: [0, 0, 0],
  SLICK: [4, 2, -2],
  GRIP: [-2, 0, 6],
};
const TRACKS = {
  STREET: [2, 1, 1, 2400],
  RING: [1, 1, 2, 3000],
  ALPINE: [1, 2, 3, 3600],
};
const WEATHERS = ["CLEAR", "RAIN", "FOG"];

function effectiveStats(racer) {
  const [ds, da, dh] = VEHICLES[racer.vehicle];
  const [ts, ta, th] = SETUPS[racer.setup];
  const bound = (value) => Math.max(0, Math.min(120, value));
  return [bound(racer.speed + ds + ts), bound(racer.accel + da + ta), bound(racer.handling + dh + th)];
}

function buildRacer(id, vehicle, speed, accel, handling, setup = "BALANCED") {
  if (!id || !VEHICLES[vehicle] || !SETUPS[setup]) return null;
  const stats = [speed, accel, handling];
  if (!stats.every((value) => Number.isInteger(value) && value >= 1 && value <= 100)) return null;
  return { racerId: id, vehicle, setup, speed, accel, handling, points: 0, races: 0, bestMs: 0 };
}

function toRecord(racer) {
  return {
    id: racer.racerId, vehicle: racer.vehicle, setup: racer.setup,
    speed: racer.speed, accel: racer.accel, handling: racer.handling,
    points: racer.points, races: racer.races, best_ms: racer.bestMs,
  };
}

function fromRecord(record) {
  const racer = {
    racerId: record.id, vehicle: record.vehicle, setup: record.setup,
    speed: record.speed, accel: record.accel, handling: record.handling,
    points: record.points, races: record.races, bestMs: record.best_ms,
  };
  return effectiveStats(racer) ? racer : null;
}

module.exports = {
  VEHICLES, SETUPS, TRACKS, WEATHERS,
  effectiveStats, buildRacer, toRecord, fromRecord,
};
