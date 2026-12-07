"use strict";
// Stateful operations, policy validation, and integer tick simulation.

const {
  PLANETS, STRUCTURES, MAX_LEVEL,
  colonyCapacity, colonyScore, createColony,
  invariantsHold, structureLevel,
} = require("./domain");

function createOps(repo, journal) {
  const success = (text) => ({ code: "OK", text });
  const failure = (code) => ({ code, text: null });

  function found(id, planet) {
    if (repo.find(id) !== undefined) {
      return failure("DUPLICATE");
    }
    if (!Object.prototype.hasOwnProperty.call(PLANETS, planet)) {
      return failure("PLANET");
    }
    const colony = createColony(id, planet);
    repo.add(colony);
    return success(`FOUND id=${id} planet=${planet} tick=0 score=${colonyScore(colony)}`);
  }

  function build(id, kind) {
    const colony = repo.find(id);
    if (colony === undefined) {
      return failure("NOT_FOUND");
    }
    if (!Object.prototype.hasOwnProperty.call(STRUCTURES, kind)) {
      return failure("STRUCTURE");
    }
    const current = structureLevel(colony, kind);
    if (current >= MAX_LEVEL) {
      return failure("MAX_LEVEL");
    }
    const base = STRUCTURES[kind];
    const credits = base.credits * (current + 1);
    const minerals = base.minerals * (current + 1);
    if (colony.credits < credits || colony.minerals < minerals) {
      return failure("RESOURCES");
    }
    journal.record(colony);
    colony.credits -= credits;
    colony.minerals -= minerals;
    const entry = colony.structures.find((item) => item.type === kind);
    if (entry === undefined) {
      colony.structures.push({ type: kind, level: 1 });
    } else {
      entry.level += 1;
    }
    if (!invariantsHold(colony)) {
      return failure("ARG");
    }
    return success(`BUILD id=${id} structure=${kind} level=${current + 1}`
      + ` credits=${colony.credits} minerals=${colony.minerals}`);
  }

  function advance(id, ticks) {
    const colony = repo.find(id);
    if (colony === undefined) {
      return failure("NOT_FOUND");
    }
    journal.record(colony);
    for (let step = 0; step < ticks; step += 1) {
      const farm = structureLevel(colony, "farm");
      const habitat = structureLevel(colony, "habitat");
      const extractor = structureLevel(colony, "extractor");
      const lab = structureLevel(colony, "lab");
      const solar = structureLevel(colony, "solar");
      colony.food += farm * 8 - Math.floor(colony.pop / 10);
      colony.oxygen += habitat * 5 - Math.floor(colony.pop / 12);
      colony.minerals += extractor * (8 + PLANETS[colony.planet].mineral);
      colony.credits += solar * 12 + Math.floor(colony.pop / 10);
      colony.research += lab * 6 + Math.floor(colony.pop / 25);
      if (colony.food < 0) {
        colony.food = 0;
        colony.pop = Math.max(0, colony.pop - 2);
      }
      if (colony.oxygen < 0) {
        colony.oxygen = 0;
        colony.pop = Math.max(0, colony.pop - 2);
      }
      const capacity = colonyCapacity(colony);
      if (colony.food >= 6 && colony.oxygen >= 6 && colony.pop < capacity) {
        colony.pop = Math.min(capacity, colony.pop + 2);
      }
      colony.tick += 1;
    }
    if (!invariantsHold(colony)) {
      return failure("ARG");
    }
    return success(`ADVANCE id=${id} ticks=${ticks} tick=${colony.tick}`
      + ` pop=${colony.pop} food=${colony.food} oxygen=${colony.oxygen}`
      + ` score=${colonyScore(colony)}`);
  }

  function demolish(id, kind) {
    const colony = repo.find(id);
    if (colony === undefined) {
      return failure("NOT_FOUND");
    }
    const level = structureLevel(colony, kind);
    if (level === 0) {
      return failure("NOT_FOUND");
    }
    const base = STRUCTURES[kind];
    const refundCredits = Math.floor(base.credits * level / 2);
    const refundMinerals = Math.floor(base.minerals * level / 4);
    journal.record(colony);
    colony.credits += refundCredits;
    colony.minerals += refundMinerals;
    colony.structures.forEach((entry) => {
      if (entry.type === kind) {
        entry.level -= 1;
      }
    });
    colony.structures = colony.structures.filter((entry) => entry.level > 0);
    return success(`DEMOLISH id=${id} structure=${kind} level=${level - 1}`
      + ` credits=${colony.credits} minerals=${colony.minerals}`);
  }

  function undo(id) {
    if (repo.find(id) === undefined) {
      return failure("NOT_FOUND");
    }
    const restored = journal.undo(repo, id);
    if (restored === null) {
      return failure("EMPTY");
    }
    return success(`UNDO id=${id} tick=${restored.tick} score=${colonyScore(restored)}`);
  }

  return { found, build, advance, demolish, undo };
}

module.exports = { createOps };
