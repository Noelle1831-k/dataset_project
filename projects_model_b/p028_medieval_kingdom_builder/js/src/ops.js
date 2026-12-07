"use strict";

const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { intArg, wordArg } = require("./lexer");
const { formatState } = require("./metrics");

function createEngine() {
  const engine = {
    realm: domain.createKingdom(),
    journal: createJournal(),
  };

  function fail(code) {
    console.log("ERR " + code);
    return code;
  }

  function repository() {
    if (!engine.realm.initialized) {
      fail("NO_KINGDOM");
      return null;
    }
    return createRegistry(engine.realm);
  }

  function emit(line) {
    console.log(line + " " + formatState(engine.realm));
  }

  function hasOnly(pairs, keys) {
    const actual = Object.keys(pairs);
    if (actual.length !== keys.length) {
      return false;
    }
    for (let index = 0; index < actual.length; index += 1) {
      if (!keys.includes(actual[index])) {
        return false;
      }
    }
    return true;
  }

  function advanceOne(realm) {
    const repo = createRegistry(realm);
    const farms = repo.levelSum(1);
    const markets = repo.levelSum(2);
    const castles = repo.levelSum(0);
    const barracks = repo.levelSum(3);
    const allies = domain.allyCount(realm.treaties);
    realm.turn += 1;
    realm.gold = domain.clamp(realm.gold + 5 + 8 * markets + 2 * allies, 0, domain.RESOURCE_CAP);
    realm.food = domain.clamp(realm.food + 4 + 6 * farms, 0, domain.RESOURCE_CAP);
    realm.wood = domain.clamp(realm.wood + 2 + 2 * farms, 0, domain.RESOURCE_CAP);
    realm.stone = domain.clamp(realm.stone + 1 + castles, 0, domain.RESOURCE_CAP);
    realm.army = domain.clamp(realm.army + 4 * barracks, 0, domain.MAX_ARMY);
    const balance = realm.food - Math.floor(realm.pop / 3);
    if (balance < 0) {
      realm.food = 0;
      realm.pop = domain.clamp(realm.pop - 2, 1, domain.MAX_POP);
      realm.famines += 1;
    } else {
      realm.food = domain.clamp(balance, 0, domain.RESOURCE_CAP);
      if (balance >= 20) {
        realm.pop = domain.clamp(realm.pop + 1, 1, domain.MAX_POP);
      }
    }
  }

  engine.init = function init(pairs) {
    const allowed = ["gold", "food", "wood", "stone", "pop", "army"];
    const keys = Object.keys(pairs);
    if (Object.keys(pairs).some((key) => !allowed.includes(key)) || keys.length < 4) {
      return fail("BAD_ARG");
    }
    if (engine.realm.initialized) {
      return fail("ALREADY_INIT");
    }
    const [gold, goldErr] = intArg(pairs, "gold", null, true);
    if (goldErr) {
      return fail(goldErr);
    }
    const [food, foodErr] = intArg(pairs, "food", null, true);
    if (foodErr) {
      return fail(foodErr);
    }
    const [wood, woodErr] = intArg(pairs, "wood", null, true);
    if (woodErr) {
      return fail(woodErr);
    }
    const [stone, stoneErr] = intArg(pairs, "stone", null, true);
    if (stoneErr) {
      return fail(stoneErr);
    }
    const [pop, popErr] = intArg(pairs, "pop", 10, false);
    if (popErr) {
      return fail(popErr);
    }
    const [army, armyErr] = intArg(pairs, "army", 0, false);
    if (armyErr) {
      return fail(armyErr);
    }
    const pools = [gold, food, wood, stone];
    for (let index = 0; index < pools.length; index += 1) {
      if (pools[index] < 0 || pools[index] > domain.RESOURCE_CAP) {
        return fail("BAD_VALUE");
      }
    }
    if (pop < 1 || pop > domain.MAX_POP || army < 0 || army > domain.MAX_ARMY) {
      return fail("BAD_VALUE");
    }
    const realm = engine.realm;
    realm.initialized = true;
    realm.gold = gold;
    realm.food = food;
    realm.wood = wood;
    realm.stone = stone;
    realm.pop = pop;
    realm.army = army;
    realm.turn = 0;
    emit("INIT ok=1");
    return "OK";
  };

  engine.build = function build(pairs) {
    if (!hasOnly(pairs, ["type"])) {
      return fail("BAD_ARG");
    }
    const repo = repository();
    if (repo === null) {
      return "NO_KINGDOM";
    }
    const kind = domain.STRUCTURE_INDEX[pairs.type];
    if (kind === undefined) {
      return fail("BAD_TYPE");
    }
    if (repo.full()) {
      return fail("MAX_STRUCTURES");
    }
    const cost = domain.buildCost(kind);
    if (!repo.affordable(cost)) {
      return fail("NO_RESOURCES");
    }
    engine.journal.record(engine.realm);
    repo.pay(cost);
    const item = repo.add(kind);
    emit(
      "BUILD ok=1 id=" + item.sid +
      " type=" + domain.kindName(kind) +
      " level=1 cost_gold=" + cost[0] +
      " cost_wood=" + cost[1] +
      " cost_stone=" + cost[2]
    );
    return "OK";
  };

  engine.upgrade = function upgrade(pairs) {
    if (!hasOnly(pairs, ["id"])) {
      return fail("BAD_ARG");
    }
    const repo = repository();
    if (repo === null) {
      return "NO_KINGDOM";
    }
    const [sid, sidErr] = intArg(pairs, "id", null, true);
    if (sidErr) {
      return fail(sidErr);
    }
    const item = repo.find(sid);
    if (item === undefined) {
      return fail("NOT_FOUND");
    }
    if (item.level >= domain.MAX_LEVEL) {
      return fail("MAX_LEVEL");
    }
    const cost = domain.upgradeCost(item.kind, item.level);
    if (!repo.affordable(cost)) {
      return fail("NO_RESOURCES");
    }
    engine.journal.record(engine.realm);
    repo.pay(cost);
    item.level += 1;
    emit(
      "UPGRADE ok=1 id=" + item.sid +
      " type=" + domain.kindName(item.kind) +
      " level=" + item.level +
      " cost_gold=" + cost[0] +
      " cost_wood=" + cost[1] +
      " cost_stone=" + cost[2]
    );
    return "OK";
  };

  engine.tick = function tick(pairs) {
    if (!hasOnly(pairs, ["turns"])) {
      return fail("BAD_ARG");
    }
    if (repository() === null) {
      return "NO_KINGDOM";
    }
    const [turns, turnsErr] = intArg(pairs, "turns", null, true);
    if (turnsErr) {
      return fail(turnsErr);
    }
    if (turns < 1 || turns > domain.MAX_TURNS) {
      return fail("BAD_VALUE");
    }
    engine.journal.record(engine.realm);
    for (let step = 0; step < turns; step += 1) {
      advanceOne(engine.realm);
    }
    emit("TICK ok=1 turns=" + turns + " famine_total=" + engine.realm.famines);
    return "OK";
  };

  engine.diplomacy = function diplomacy(pairs) {
    if (!hasOnly(pairs, ["faction", "stance"])) {
      return fail("BAD_ARG");
    }
    if (repository() === null) {
      return "NO_KINGDOM";
    }
    const [faction, factionErr] = wordArg(pairs, "faction");
    if (factionErr) {
      return fail(factionErr);
    }
    const stance = domain.STANCE_INDEX[pairs.stance];
    if (stance === undefined) {
      return fail("BAD_STANCE");
    }
    const current = engine.realm.treaties[faction];
    if (current === stance) {
      return fail("DUPLICATE");
    }
    if (current === undefined && domain.treatySize(engine.realm.treaties) >= domain.MAX_TREATIES) {
      return fail("MAX_TREATIES");
    }
    engine.journal.record(engine.realm);
    engine.realm.treaties[faction] = stance;
    emit(
      "DIPLOMACY ok=1 faction=" + faction +
      " stance=" + domain.stanceName(stance) +
      " treaties=" + domain.treatySize(engine.realm.treaties) +
      " allies=" + domain.allyCount(engine.realm.treaties)
    );
    return "OK";
  };

  engine.march = function march(pairs) {
    if (!hasOnly(pairs, ["faction", "troops"])) {
      return fail("BAD_ARG");
    }
    const repo = repository();
    if (repo === null) {
      return "NO_KINGDOM";
    }
    const [faction, factionErr] = wordArg(pairs, "faction");
    if (factionErr) {
      return fail(factionErr);
    }
    const [troops, troopsErr] = intArg(pairs, "troops", null, true);
    if (troopsErr) {
      return fail(troopsErr);
    }
    if (troops < 1 || troops > domain.MAX_ARMY) {
      return fail("BAD_VALUE");
    }
    const stored = engine.realm.treaties[faction];
    const stance = stored === undefined ? domain.STANCE_NEUTRAL : stored;
    if (stance === domain.STANCE_ALLY) {
      return fail("ALLIED");
    }
    if (engine.realm.army < troops) {
      return fail("NO_ARMY");
    }
    engine.journal.record(engine.realm);
    let foe = 40 + (domain.factionHash(faction) % 60);
    if (stance === 1) {
      foe -= 15;
    } else {
      foe += 10;
    }
    const power = troops * 2 + domain.kingdomDefense(engine.realm);
    engine.realm.army -= troops;
    let result;
    let loot;
    if (power >= foe) {
      loot = 10 + Math.floor(troops / 5);
      engine.realm.gold = domain.clamp(engine.realm.gold + loot, 0, domain.RESOURCE_CAP);
      engine.realm.wins += 1;
      result = "win";
    } else {
      loot = 0;
      engine.realm.army = domain.clamp(
        engine.realm.army - Math.floor(troops / 2),
        0,
        domain.MAX_ARMY
      );
      engine.realm.gold = domain.clamp(engine.realm.gold - 25, 0, domain.RESOURCE_CAP);
      engine.realm.losses += 1;
      result = "loss";
    }
    emit(
      "MARCH ok=1 faction=" + faction +
      " result=" + result +
      " power=" + power +
      " foe=" + foe +
      " troops=" + troops +
      " loot=" + loot +
      " wins=" + engine.realm.wins +
      " losses=" + engine.realm.losses
    );
    return "OK";
  };

  engine.rollback = function rollback(pairs) {
    if (!hasOnly(pairs, ["steps"])) {
      return fail("BAD_ARG");
    }
    if (repository() === null) {
      return "NO_KINGDOM";
    }
    const [steps, stepsErr] = intArg(pairs, "steps", null, true);
    if (stepsErr) {
      return fail(stepsErr);
    }
    if (steps < 1 || steps > domain.JOURNAL_LIMIT) {
      return fail("BAD_VALUE");
    }
    const restored = engine.journal.restore(steps);
    if (restored === null) {
      return fail("NO_HISTORY");
    }
    engine.realm = restored;
    emit("ROLLBACK ok=1 steps=" + steps + " restored=" + steps);
    return "OK";
  };

  return engine;
}

module.exports = { createEngine };
