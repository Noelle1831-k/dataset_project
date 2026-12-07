"use strict";

const { hasOwn, hasExactKeys, hasOnlyKeys, toInt, pickEnum } = require("./lexer");
const {
  WEATHERS, COUNT_LOW, COUNT_HIGH, CONF_LOW, CONF_HIGH, MAX_JOURNAL,
  scorePoints, makeSpecies, makeObservation, cloneObservation,
} = require("./domain");

function createEngine(registry, journal) {
  function registerSpecies(kv) {
    const species = makeSpecies(kv);
    if (species === null) {
      return { code: "BAD_ARG", data: null };
    }
    if (registry.getSpecies(species.sid) !== undefined) {
      return { code: "DUP", data: null };
    }
    if (!registry.addSpecies(species)) {
      return { code: "LIMIT", data: null };
    }
    journal.push({ kind: "species_add", sid: species.sid });
    return { code: "OK", data: { sid: species.sid, rarity: species.rarity } };
  }

  function observe(kv) {
    if (!hasExactKeys(kv, ["oid", "sid", "count", "conf", "weather"])) {
      return { code: "BAD_ARG", data: null };
    }
    const species = registry.getSpecies(kv.sid);
    if (species === undefined) {
      return { code: "NOTFOUND", data: null };
    }
    if (registry.getObservation(kv.oid) !== undefined) {
      return { code: "DUP", data: null };
    }
    const observation = makeObservation(kv, species);
    if (observation === null) {
      return { code: "BAD_ARG", data: null };
    }
    if (!registry.addObservation(observation)) {
      return { code: "LIMIT", data: null };
    }
    journal.push({ kind: "obs_add", oid: observation.oid });
    return { code: "OK", data: { oid: observation.oid, points: observation.points } };
  }

  function update(kv) {
    if (!hasOnlyKeys(kv, ["oid", "count", "conf", "weather"]) || !hasOwn(kv, "oid")) {
      return { code: "BAD_ARG", data: null };
    }
    if (Object.keys(kv).length === 1) {
      return { code: "BAD_ARG", data: null };
    }
    const observation = registry.getObservation(kv.oid);
    if (observation === undefined) {
      return { code: "NOTFOUND", data: null };
    }
    const revised = cloneObservation(observation);
    if (hasOwn(kv, "count")) {
      const count = toInt(kv.count, COUNT_LOW, COUNT_HIGH);
      if (!count.ok) {
        return { code: "BAD_ARG", data: null };
      }
      revised.count = count.value;
    }
    if (hasOwn(kv, "conf")) {
      const conf = toInt(kv.conf, CONF_LOW, CONF_HIGH);
      if (!conf.ok) {
        return { code: "BAD_ARG", data: null };
      }
      revised.conf = conf.value;
    }
    if (hasOwn(kv, "weather")) {
      const weather = pickEnum(kv.weather, WEATHERS);
      if (weather === null) {
        return { code: "BAD_ARG", data: null };
      }
      revised.weather = weather;
    }
    const species = registry.getSpecies(revised.sid);
    revised.points = scorePoints(species.rarity, revised.count, revised.conf);
    journal.push({ kind: "obs_update", obs: cloneObservation(observation) });
    registry.replaceObservation(revised);
    return { code: "OK", data: { oid: revised.oid, points: revised.points } };
  }

  function remove(kv) {
    if (!hasExactKeys(kv, ["oid"])) {
      return { code: "BAD_ARG", data: null };
    }
    const observation = registry.getObservation(kv.oid);
    if (observation === undefined) {
      return { code: "NOTFOUND", data: null };
    }
    journal.push({ kind: "obs_remove", obs: cloneObservation(observation) });
    registry.dropObservation(observation.oid);
    return { code: "OK", data: { oid: observation.oid } };
  }

  function revert(entry) {
    if (entry === null) {
      return;
    }
    if (entry.kind === "species_add") {
      registry.dropSpecies(entry.sid);
    } else if (entry.kind === "obs_add") {
      registry.dropObservation(entry.oid);
    } else if (entry.kind === "obs_update") {
      registry.replaceObservation(cloneObservation(entry.obs));
    } else if (entry.kind === "obs_remove") {
      registry.addObservation(cloneObservation(entry.obs));
    }
  }

  function rollback(kv) {
    if (!hasExactKeys(kv, ["n"])) {
      return { code: "BAD_ARG", data: null };
    }
    const count = toInt(kv.n, 1, MAX_JOURNAL);
    if (!count.ok) {
      return { code: "BAD_ARG", data: null };
    }
    if (count.value > journal.depth()) {
      return { code: "RANGE", data: null };
    }
    for (let step = 0; step < count.value; step += 1) {
      revert(journal.popLast());
    }
    return { code: "OK", data: { undone: count.value, depth: journal.depth() } };
  }

  return {
    registerSpecies: registerSpecies,
    observe: observe,
    update: update,
    remove: remove,
    rollback: rollback,
  };
}

module.exports = { createEngine };
