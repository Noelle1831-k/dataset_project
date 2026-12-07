"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const metrics = require("./metrics");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  return {
    registry: registry,
    journal: journal,

    init(fields) {
      lexer.rejectUnknown(fields, ["track", "laps", "limit"]);
      const track = lexer.decodeWord(fields, "track", 1, 24, "monza");
      const laps = lexer.decodeInt(fields, "laps", 1, 9, 3);
      const limit = lexer.decodeInt(fields, "limit", 50, 20000, 900);
      registry.reset(track, laps, limit);
      journal.clear();
      return ["OK INIT track=" + track + " laps=" + String(laps) +
        " limit=" + String(limit) + " target=" +
        String(domain.targetDistance(registry.getSession()))];
    },

    register(fields) {
      lexer.rejectUnknown(fields, ["id", "name", "speed", "grip", "fuel"]);
      lexer.requireKeys(fields, ["id", "name", "speed", "grip", "fuel"]);
      const cid = lexer.decodeId(fields, "id", 1, 16);
      const name = lexer.decodeWord(fields, "name", 1, 16);
      const speed = lexer.decodeInt(fields, "speed", 10, 400);
      const grip = lexer.decodeInt(fields, "grip", 0, 100);
      const fuel = lexer.decodeInt(fields, "fuel", 10, 999);
      if (!registry.hasSession()) {
        throw new lexer.Fault("STATE");
      }
      if (registry.find(cid) !== null) {
        throw new lexer.Fault("DUP");
      }
      registry.add(domain.createCar(cid, name, speed, grip, fuel));
      return ["OK REGISTER id=" + cid + " speed=" + String(speed) +
        " grip=" + String(grip) + " fuel=" + String(fuel)];
    },

    move(fields) {
      lexer.rejectUnknown(fields, ["id", "dist", "mode"]);
      lexer.requireKeys(fields, ["id", "dist"]);
      const cid = lexer.decodeId(fields, "id", 1, 16);
      const dist = lexer.decodeInt(fields, "dist", 1, 500);
      const mode = lexer.decodeChoice(fields, "mode", domain.MODE_NAMES, "normal");
      if (!registry.hasSession()) {
        throw new lexer.Fault("STATE");
      }
      const car = registry.find(cid);
      if (car === null) {
        throw new lexer.Fault("NOTFOUND");
      }
      if (!domain.isActive(car)) {
        throw new lexer.Fault("STATE");
      }
      const table = domain.modeOf(mode);
      const cap = Math.floor((car.speed * table.mult) / 100);
      const actual = dist < cap ? dist : cap;
      const fuelCost = Math.floor((actual * table.fuelNum) / 10);
      if (car.fuel < fuelCost) {
        car.status = domain.STATUS_OUT_OF_FUEL;
        throw new lexer.Fault("FUEL");
      }
      const wearTotal = car.wear + Math.floor(actual / table.wearDiv);
      if (wearTotal >= 100) {
        car.wear = 100;
        car.status = domain.STATUS_WORN;
        throw new lexer.Fault("WORN");
      }
      const snap = domain.snapshotOf(car);
      journal.push(snap);
      const ticksAdded = Math.floor((actual * 100) / car.speed) +
        Math.floor((100 - car.grip) / 5) + table.lat;
      car.dist += actual;
      car.ticks += ticksAdded;
      car.fuel -= fuelCost;
      car.wear = wearTotal;
      car.moves += 1;
      if (actual === cap) {
        car.bonus += table.bonus;
      }
      const bands = Math.floor(car.dist / 250) - Math.floor(snap[1] / 250);
      if (bands > 0) {
        car.bonus += bands * 25;
      }
      const session = registry.getSession();
      if (car.dist >= domain.targetDistance(session)) {
        car.status = car.ticks <= session.limit
          ? domain.STATUS_FINISHED : domain.STATUS_TIMEOUT;
      }
      session.moves += 1;
      return ["OK MOVE id=" + car.cid + " dist=" + String(actual) +
        " ticks=" + String(ticksAdded) + " fuel=" + String(car.fuel) +
        " wear=" + String(car.wear) + " bonus=" + String(car.bonus) +
        " status=" + car.status];
    },

    undo(fields) {
      lexer.rejectUnknown(fields, ["n"]);
      const count = lexer.decodeInt(fields, "n", 1, 100, 1);
      if (!registry.hasSession()) {
        throw new lexer.Fault("STATE");
      }
      const picked = journal.takeBack(count);
      if (picked === null) {
        throw new lexer.Fault("RANGE");
      }
      let restored = 0;
      for (const snap of picked) {
        const car = registry.find(snap[0]);
        if (car !== null) {
          domain.restoreCar(car, snap);
          restored += 1;
        }
      }
      registry.getSession().undos += 1;
      return ["OK UNDO n=" + String(count) + " restored=" + String(restored)];
    },

    score(fields) {
      lexer.rejectUnknown(fields, ["id"]);
      lexer.requireKeys(fields, ["id"]);
      const cid = lexer.decodeId(fields, "id", 1, 16);
      if (!registry.hasSession()) {
        throw new lexer.Fault("STATE");
      }
      const car = registry.find(cid);
      if (car === null) {
        throw new lexer.Fault("NOTFOUND");
      }
      if (car.moves === 0) {
        throw new lexer.Fault("EMPTY");
      }
      const value = metrics.scoreOf(car, registry.getSession());
      return ["OK SCORE id=" + car.cid + " score=" + String(value) +
        " dist=" + String(car.dist) + " ticks=" + String(car.ticks) +
        " bonus=" + String(car.bonus) + " wear=" + String(car.wear)];
    },

    state(fields) {
      lexer.rejectUnknown(fields, []);
      if (!registry.hasSession()) {
        throw new lexer.Fault("STATE");
      }
      return metrics.snapshotLines(registry);
    },
  };
}

module.exports = { createEngine };
