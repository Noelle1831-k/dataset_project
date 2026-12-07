"use strict";

const {
  BUILD_SPECS, MAX_LEVEL, PLANETS, GameError, createState,
  restoreState, snapshotState, structureLabel,
} = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { decodeInt } = require("./lexer");

const NAME_PATTERN = /^[A-Za-z][A-Za-z0-9_-]{0,19}$/;
const has = (object, key) => Object.prototype.hasOwnProperty.call(object, key);

function createEngine() {
  let state = null;
  let registry = createRegistry();
  let journal = createJournal();

  function requireArgs(args, allowed) {
    for (const key of Object.keys(args)) {
      if (!allowed.includes(key)) {
        throw new GameError("ARG", "key=" + key);
      }
    }
  }

  function ready() {
    if (state === null) {
      throw new GameError("STATE", "init_required");
    }
  }

  function save() {
    const snap = { state: snapshotState(state), registry: registry.snapshot() };
    journal.push(snap);
    return snap;
  }

  function load(snap) {
    restoreState(state, snap.state);
    registry.restore(snap.registry);
  }

  function initColony(args) {
    requireArgs(args, ["name", "planet"]);
    if (!has(args, "name") || !has(args, "planet")) {
      throw new GameError("ARG", "missing=name_planet");
    }
    const name = args.name;
    const planet = args.planet.toLowerCase();
    if (!NAME_PATTERN.test(name)) {
      throw new GameError("ARG", "key=name");
    }
    if (!has(PLANETS, planet)) {
      throw new GameError("ARG", "key=planet");
    }
    state = createState(name, planet);
    registry = createRegistry();
    journal = createJournal();
    return [`OK INIT name=${name} planet=${planet} turn=0`];
  }

  function build(args) {
    requireArgs(args, ["kind"]);
    ready();
    if (!has(args, "kind")) {
      throw new GameError("ARG", "missing=kind");
    }
    const kind = args.kind.toLowerCase();
    if (!has(BUILD_SPECS, kind)) {
      throw new GameError("ARG", "key=kind");
    }
    const count = registry.countKind(kind);
    const credits = BUILD_SPECS[kind].credits * (count + 1);
    const alloy = BUILD_SPECS[kind].alloy * (count + 1);
    if (state.credits < credits) {
      throw new GameError("RESOURCE", "credits");
    }
    if (state.alloy < alloy) {
      throw new GameError("RESOURCE", "alloy");
    }
    save();
    const item = registry.add(kind, 1);
    state.credits -= credits;
    state.alloy -= alloy;
    state.built += 1;
    journal.record(state.turn, "BUILD", "id=" + structureLabel(item.id));
    return [`OK BUILD id=${structureLabel(item.id)} kind=${kind} level=1 credits=${state.credits} alloy=${state.alloy}`];
  }

  function upgrade(args) {
    requireArgs(args, ["id"]);
    ready();
    if (!has(args, "id")) {
      throw new GameError("ARG", "missing=id");
    }
    const item = registry.get(args.id);
    if (item === null) {
      throw new GameError("NOT_FOUND", "id=" + args.id.toUpperCase());
    }
    if (item.level >= MAX_LEVEL) {
      throw new GameError("LIMIT", "level");
    }
    const credits = 90 + item.level * 70;
    const alloy = 20 + item.level * 15;
    if (state.credits < credits) {
      throw new GameError("RESOURCE", "credits");
    }
    if (state.alloy < alloy) {
      throw new GameError("RESOURCE", "alloy");
    }
    save();
    item.level += 1;
    state.credits -= credits;
    state.alloy -= alloy;
    state.upgraded += 1;
    journal.record(state.turn, "UPGRADE", "id=" + structureLabel(item.id));
    return [`OK UPGRADE id=${structureLabel(item.id)} level=${item.level} credits=${state.credits} alloy=${state.alloy}`];
  }

  function oneTick() {
    let creditGain = 0;
    let alloyGain = 0;
    let foodGain = 0;
    let researchGain = 0;
    for (const item of registry.items()) {
      if (item.kind === "solar") {
        creditGain += item.level + 4;
      } else if (item.kind === "extractor") {
        alloyGain += 2 * item.level + 3;
        foodGain += 1 + (state.planet === "terra" ? 1 : 0);
        if (state.planet === "mars") {
          alloyGain += 1;
        }
      } else if (item.kind === "lab") {
        researchGain += item.level + 2;
        if (state.planet === "europa") {
          researchGain += 1;
        }
      }
    }
    const need = Math.floor((state.pop + 4) / 5);
    const upkeep = registry.items().length * 2 + Math.floor(state.pop / 10);
    const capacity = registry.capacity();
    const availableFood = state.food + foodGain;
    const shortage = availableFood < need;
    state.credits = Math.max(0, state.credits + creditGain - upkeep);
    state.alloy += alloyGain;
    state.food = Math.max(0, availableFood - need);
    state.research += researchGain;
    if (shortage) {
      state.morale -= 300;
      state.shortages += 1;
    } else {
      state.morale += 50;
    }
    const crowded = state.pop > capacity;
    if (crowded) {
      state.morale -= 250;
      state.overcrowded += 1;
    }
    state.morale = Math.max(0, Math.min(10000, state.morale));
    state.turn += 1;
    if (shortage || crowded || state.morale < 3000) {
      state.alerts += 1;
    }
    if (shortage && state.morale < 2000 && state.pop > 0) {
      state.pop -= 1;
    } else if (capacity >= state.pop + 1 && state.food >= 20 &&
               state.morale >= 5000 && state.turn % 3 === 0) {
      state.pop += 1;
    }
  }

  function step(args) {
    requireArgs(args, ["ticks"]);
    ready();
    if (!has(args, "ticks")) {
      throw new GameError("ARG", "missing=ticks");
    }
    const ticks = decodeInt(args.ticks, 1, 50);
    if (ticks === null) {
      throw new GameError("BOUNDS", "key=ticks");
    }
    save();
    for (let tick = 0; tick < ticks; tick += 1) {
      oneTick();
    }
    journal.record(state.turn, "STEP", "ticks=" + String(ticks));
    return [`OK STEP ticks=${ticks} turn=${state.turn} credits=${state.credits} alloy=${state.alloy} food=${state.food} research=${state.research} pop=${state.pop} morale=${state.morale}`];
  }

  function rollback(args) {
    requireArgs(args, ["steps"]);
    ready();
    let steps = 1;
    if (has(args, "steps")) {
      steps = decodeInt(args.steps, 1, 100000);
      if (steps === null) {
        throw new GameError("BOUNDS", "key=steps");
      }
    }
    const snap = journal.rewind(steps);
    if (snap === null) {
      throw new GameError("EMPTY", "history");
    }
    load(snap);
    state.rollbacks += 1;
    journal.record(state.turn, "ROLLBACK", "steps=" + String(steps));
    return [`OK ROLLBACK steps=${steps} turn=${state.turn} structures=${registry.items().length}`];
  }

  return {
    initColony, build, upgrade, step, rollback,
    getState: () => state,
    getRegistry: () => registry,
    getJournal: () => journal,
  };
}

module.exports = { createEngine };
