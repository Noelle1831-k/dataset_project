"use strict";

const {
  CAPITAL, OWNER_PLAYER, buildWorld, capacity, terrainDef, validateTerritory,
} = require("./domain");
const { createJournal } = require("./journal");
const { LexError, intArg } = require("./lexer");
const { renderTerritory } = require("./metrics");
const { createRegistry } = require("./registry");

function makeOk(...lines) {
  return { ok: true, code: "", lines };
}

function makeErr(code) {
  return { ok: false, code, lines: [] };
}

function idArg(args, key) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) throw new LexError("MISSING_ARG");
  return args[key].toUpperCase();
}

function factionName(args) {
  if (!Object.prototype.hasOwnProperty.call(args, "name")) throw new LexError("MISSING_ARG");
  const raw = args.name;
  if (!/^[A-Za-z0-9_-]{1,16}$/.test(raw)) throw new LexError("BAD_ARG");
  return raw.toUpperCase();
}

function createEngine() {
  const engine = {
    registry: createRegistry(),
    journal: createJournal(),
    gold: 0,
    turn: 0,
    faction: "",
    initialized: false,
  };

  engine.snapshot = function snapshot() {
    return {
      faction: engine.faction, gold: engine.gold, turn: engine.turn,
      initialized: engine.initialized, registry: engine.registry.clone(),
    };
  };

  engine.restore = function restore(snap) {
    engine.registry = snap.registry.clone();
    engine.faction = snap.faction;
    engine.gold = snap.gold;
    engine.turn = snap.turn;
    engine.initialized = snap.initialized;
  };

  engine.record = function record(label) {
    engine.journal.push(label, engine.snapshot());
  };

  engine.init = function init(args) {
    if (engine.initialized) return makeErr("ALREADY_INIT");
    const name = factionName(args);
    engine.record("INIT");
    engine.registry = createRegistry(buildWorld());
    if (!engine.registry.all().every(validateTerritory)) return makeErr("CORRUPT");
    engine.faction = name;
    engine.gold = 40;
    engine.turn = 0;
    engine.initialized = true;
    return makeOk(`OK INIT faction=${name} territories=${engine.registry.counters().count} gold=${engine.gold}`);
  };

  engine.recruit = function recruit(args) {
    if (!engine.initialized) return makeErr("NOT_INIT");
    const troops = intArg(args, "troops", 1, 60);
    const capital = engine.registry.get(CAPITAL);
    if (!capital || capital.owner !== OWNER_PLAYER) return makeErr("NOT_OWNED");
    if (capital.troops + troops > capacity(capital)) return makeErr("CAPACITY");
    const cost = troops * 2;
    if (engine.gold < cost) return makeErr("NO_GOLD");
    engine.record("RECRUIT");
    engine.gold -= cost;
    capital.troops += troops;
    return makeOk(`OK RECRUIT troops=${troops} gold=${engine.gold} capital_troops=${capital.troops}`);
  };

  engine.fortify = function fortify(args) {
    if (!engine.initialized) return makeErr("NOT_INIT");
    const tid = idArg(args, "territory");
    const points = intArg(args, "points", 1, 10);
    const target = engine.registry.get(tid);
    if (!target) return makeErr("NOT_FOUND");
    if (target.owner !== OWNER_PLAYER) return makeErr("NOT_OWNED");
    if (target.fort + points > 10) return makeErr("MAX_FORT");
    const cost = points * 3;
    if (engine.gold < cost) return makeErr("NO_GOLD");
    engine.record("FORTIFY");
    engine.gold -= cost;
    target.fort += points;
    return makeOk(`OK FORTIFY territory=${tid} fort=${target.fort} gold=${engine.gold}`);
  };

  engine.march = function march(args) {
    if (!engine.initialized) return makeErr("NOT_INIT");
    const srcId = idArg(args, "from");
    const dstId = idArg(args, "to");
    const troops = intArg(args, "troops", 1, 400);
    if (srcId === dstId) return makeErr("SAME_TERR");
    const src = engine.registry.get(srcId);
    const dst = engine.registry.get(dstId);
    if (!src || !dst) return makeErr("NOT_FOUND");
    if (src.owner !== OWNER_PLAYER) return makeErr("NOT_OWNED");
    if (src.troops < troops) return makeErr("NO_TROOPS");
    engine.record("MARCH");
    src.troops -= troops;
    if (dst.owner === OWNER_PLAYER) {
      dst.troops += troops;
      return makeOk(`OK MARCH result=MOVE from=${srcId} to=${dstId} committed=${troops}`
        + ` source_troops=${src.troops} target_troops=${dst.troops}`);
    }
    const defense = Math.floor(dst.troops * terrainDef(dst.terrain) / 100) + dst.fort * 25;
    const attack = troops * 100;
    if (attack >= defense) {
      let losses = Math.floor(defense / 100);
      if (losses >= troops) losses = troops - 1;
      const survivors = troops - losses;
      dst.owner = OWNER_PLAYER;
      dst.troops = survivors;
      dst.fort = 0;
      return makeOk(`OK MARCH result=WIN from=${srcId} to=${dstId} committed=${troops}`
        + ` losses=${losses} survivors=${survivors} owner=PLAYER fort=0`);
    }
    const survivors = Math.floor(troops / 2);
    const losses = troops - survivors;
    src.troops += survivors;
    dst.troops = Math.max(0, dst.troops - Math.floor(attack / 300));
    return makeOk(`OK MARCH result=LOSS from=${srcId} to=${dstId} committed=${troops}`
      + ` losses=${losses} survivors=${survivors} defender_troops=${dst.troops}`);
  };

  engine.tick = function tick(args) {
    if (!engine.initialized) return makeErr("NOT_INIT");
    const turns = intArg(args, "turns", 1, 20);
    engine.record("TICK");
    let income = 0;
    for (let step = 0; step < turns; step += 1) {
      for (const territory of engine.registry.owned()) {
        const gain = territory.resource * 2;
        income += gain;
        engine.gold += gain;
        territory.troops = Math.min(capacity(territory), territory.troops + 1);
      }
      engine.turn += 1;
    }
    return makeOk(`OK TICK turns=${turns} income=${income} gold=${engine.gold}`
      + ` turn=${engine.turn} troops=${engine.registry.totalTroops()}`);
  };

  engine.rollback = function rollback(args) {
    if (!engine.initialized) return makeErr("NOT_INIT");
    const steps = intArg(args, "steps", 1, 64);
    const snap = engine.journal.rollback(steps);
    if (!snap) return makeErr("NO_HISTORY");
    engine.restore(snap);
    return makeOk(`OK ROLLBACK steps=${steps} turn=${engine.turn} gold=${engine.gold}`
      + ` journal=${engine.journal.length()}`);
  };

  engine.inspect = function inspect(args) {
    if (!engine.initialized) return makeErr("NOT_INIT");
    const target = engine.registry.get(idArg(args, "territory"));
    if (!target) return makeErr("NOT_FOUND");
    return makeOk(renderTerritory(target));
  };

  return engine;
}

module.exports = { createEngine, makeOk, makeErr, idArg, factionName };
