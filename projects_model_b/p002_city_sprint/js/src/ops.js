"use strict";

const { BAN_LIMIT, createRacer, raceTime, awardPoints } = require("./domain");

class OperationError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createOperations(registry, journal) {
  return {
    register(id, car, pace, grip) {
      if (registry.get(id) !== undefined) throw new OperationError("DUPLICATE");
      const racer = createRacer(id, car, pace, grip);
      journal.record(registry);
      registry.add(racer);
      return racer;
    },
    sprint(id, laps, traffic, weather) {
      const racer = registry.get(id);
      if (racer === undefined) throw new OperationError("NOT_FOUND");
      if (racer.penalty >= BAN_LIMIT || racer.status === "BANNED") {
        throw new OperationError("BANNED");
      }
      const time = raceTime(racer, laps, traffic, weather);
      const points = awardPoints(time);
      journal.record(registry);
      racer.score += points;
      racer.runs += 1;
      racer.bestMs = racer.bestMs < 0 ? time : Math.min(racer.bestMs, time);
      racer.status = "RACED";
      return { time, points, racer };
    },
    penalty(id, points) {
      const racer = registry.get(id);
      if (racer === undefined) throw new OperationError("NOT_FOUND");
      journal.record(registry);
      racer.penalty += points;
      racer.status = racer.penalty >= BAN_LIMIT ? "BANNED" : "PENALTY";
      return racer;
    },
  };
}

module.exports = { OperationError, createOperations };
