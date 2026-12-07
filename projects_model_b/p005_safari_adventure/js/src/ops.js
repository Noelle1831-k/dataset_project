"use strict";

const { InputError, ensureKeys, intArg, tokenArg } = require("./lexer");
const {
  DomainRuleError,
  speciesBase,
  zoneCode,
  createSighting,
  maxShots,
  sightingValue,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { selectSightings } = require("./search");
const { formatQuery, renderReport } = require("./metrics");

const MAX_RESOURCE = 1000000;
const hasOwn = (object, key) => Object.prototype.hasOwnProperty.call(object, key);

function createEngine() {
  const state = {
    initialized: false,
    registry: createRegistry(),
    journal: createJournal(),
    energy: 0,
    supplies: 0,
    days: 0,
    turn: 0,
    credits: 0,
    conservation: 0,
    photosTotal: 0,
  };

  function snapshot() {
    return {
      energy: state.energy,
      supplies: state.supplies,
      days: state.days,
      turn: state.turn,
      credits: state.credits,
      conservation: state.conservation,
      photosTotal: state.photosTotal,
      registry: state.registry.toState(),
    };
  }

  function restore(frame) {
    state.energy = frame.energy;
    state.supplies = frame.supplies;
    state.days = frame.days;
    state.turn = frame.turn;
    state.credits = frame.credits;
    state.conservation = frame.conservation;
    state.photosTotal = frame.photosTotal;
    state.registry.restore(frame.registry);
  }

  function requireResources(energy, supplies) {
    if (state.days < 1) throw new InputError("EXHAUSTED");
    if (state.energy < energy || state.supplies < supplies) {
      throw new InputError("INSUFFICIENT");
    }
  }

  function init(args) {
    ensureKeys(args, ["energy", "supplies", "days"]);
    const energy = intArg(args, "energy",
      { required: false, defaultValue: 120, lo: 1, hi: MAX_RESOURCE });
    const supplies = intArg(args, "supplies",
      { required: false, defaultValue: 40, lo: 1, hi: MAX_RESOURCE });
    const days = intArg(args, "days",
      { required: false, defaultValue: 8, lo: 1, hi: MAX_RESOURCE });
    state.initialized = true;
    state.registry.clear();
    state.journal.clear();
    state.energy = energy;
    state.supplies = supplies;
    state.days = days;
    state.turn = 0;
    state.credits = 0;
    state.conservation = 0;
    state.photosTotal = 0;
    return [`OK INIT turn=0 energy=${energy} supplies=${supplies} days=${days}`];
  }

  function register(args) {
    if (!state.initialized) throw new InputError("NO_INIT");
    ensureKeys(args, ["id", "species", "zone", "count", "distance"]);
    const ident = intArg(args, "id", { lo: 1, hi: 9999 });
    const count = intArg(args, "count", { lo: 1, hi: 50 });
    const distance = intArg(args, "distance", { lo: 0, hi: 99 });
    const species = tokenArg(args, "species");
    const zone = tokenArg(args, "zone");
    const item = createSighting(ident, species, zone, count, distance);
    if (state.registry.has(ident)) throw new InputError("DUPLICATE");
    const energyCost = 1 + Math.floor(distance / 10);
    requireResources(energyCost, 1);
    state.journal.record(snapshot());
    state.registry.add(item);
    state.energy -= energyCost;
    state.supplies -= 1;
    state.days -= 1;
    state.turn += 1;
    const value = sightingValue(item.species, item.count, item.distance);
    return [`OK REGISTER id=${ident} value=${value} energy=${state.energy} supplies=${state.supplies}`];
  }

  function photo(args) {
    ensureKeys(args, ["id", "shots"]);
    const ident = intArg(args, "id", { lo: 1, hi: 9999 });
    const shots = intArg(args, "shots", { lo: 1, hi: 5 });
    const item = state.registry.get(ident);
    if (item === undefined) throw new InputError("NOT_FOUND");
    if (item.photos + shots > maxShots(item)) throw new DomainRuleError("BAD_VALUE");
    requireResources(shots, shots * 2);
    state.journal.record(snapshot());
    item.photos += shots;
    state.energy -= shots;
    state.supplies -= shots * 2;
    state.days -= 1;
    state.photosTotal += shots;
    state.turn += 1;
    const value = sightingValue(item.species, item.count, item.distance);
    const gain = shots * Math.max(1, Math.floor(value / 8));
    state.credits += gain;
    return [
      `OK PHOTO id=${ident} shots=${shots} credits=${gain} total_credits=${state.credits} energy=${state.energy} supplies=${state.supplies}`,
    ];
  }

  function conserve(args) {
    ensureKeys(args, ["id", "effort"]);
    const ident = intArg(args, "id", { lo: 1, hi: 9999 });
    const effort = intArg(args, "effort", { lo: 1, hi: 5 });
    const item = state.registry.get(ident);
    if (item === undefined) throw new InputError("NOT_FOUND");
    requireResources(effort, effort * 2);
    let gain = effort * (3 + Math.floor(item.count / 2));
    if (item.distance <= 20) gain += 2;
    state.journal.record(snapshot());
    item.conservation += gain;
    state.conservation += gain;
    state.energy -= effort;
    state.supplies -= effort * 2;
    state.days -= 1;
    state.turn += 1;
    return [
      `OK CONSERVE id=${ident} effort=${effort} gain=${gain} total_conservation=${state.conservation} energy=${state.energy} supplies=${state.supplies}`,
    ];
  }

  function act(args, positionals) {
    if (!state.initialized) throw new InputError("NO_INIT");
    if (positionals.length !== 1) throw new InputError("BAD_ARG");
    const mode = positionals[0];
    if (mode === "PHOTO") return photo(args);
    if (mode === "CONSERVE") return conserve(args);
    throw new InputError("BAD_ARG");
  }

  function query(args) {
    if (!state.initialized) throw new InputError("NO_INIT");
    ensureKeys(args, ["species", "zone", "min_count", "min_value", "sort", "order", "limit", "mode"]);
    const species = tokenArg(args, "species", { required: false, defaultValue: "" }) || null;
    const zone = tokenArg(args, "zone", { required: false, defaultValue: "" }) || null;
    if (species !== null) speciesBase(species);
    if (zone !== null) zoneCode(zone);
    const mode = tokenArg(args, "mode", { required: false, defaultValue: "list" }).toLowerCase();
    if (mode !== "list" && mode !== "leaderboard") throw new InputError("BAD_ARG");
    const fallbackSort = mode === "leaderboard" ? "value" : "id";
    const fallbackOrder = mode === "leaderboard" ? "desc" : "asc";
    const sortKey = tokenArg(args, "sort", { required: false, defaultValue: fallbackSort }).toLowerCase();
    const order = tokenArg(args, "order", { required: false, defaultValue: fallbackOrder }).toLowerCase();
    if (!["id", "value", "count", "species"].includes(sortKey) ||
        !["asc", "desc"].includes(order)) {
      throw new InputError("BAD_ARG");
    }
    let limit = null;
    if (hasOwn(args, "limit")) limit = intArg(args, "limit", { lo: 1, hi: 1000 });
    const minCount = intArg(args, "min_count",
      { required: false, defaultValue: 0, lo: 0, hi: 50 });
    const minValue = intArg(args, "min_value",
      { required: false, defaultValue: 0, lo: 0, hi: 100000 });
    const rows = selectSightings(state.registry.all(), {
      species, zone, minCount, minValue, sortKey, order, limit,
    });
    return formatQuery(rows);
  }

  function rollback(args) {
    if (!state.initialized) throw new InputError("NO_INIT");
    ensureKeys(args, ["steps"]);
    const steps = intArg(args, "steps", { required: false, defaultValue: 1, lo: 1, hi: 100 });
    const frame = state.journal.take(steps);
    if (frame === null) throw new InputError("EMPTY");
    restore(frame);
    return [`OK ROLLBACK steps=${steps} turn=${state.turn}`];
  }

  function report(args) {
    if (!state.initialized) throw new InputError("NO_INIT");
    if (Object.keys(args).length > 0) throw new InputError("BAD_ARG");
    return renderReport(state);
  }

  return { state, init, register, act, query, rollback, report };
}

module.exports = { createEngine };
