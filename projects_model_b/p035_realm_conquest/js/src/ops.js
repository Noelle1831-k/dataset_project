"use strict";
const domain = require("./domain");
const lexer = require("./lexer");

function createOperations(registry, journal) {
  function commit() {
    const step = journal.currentStep() + 1;
    journal.record(step, registry);
    return step;
  }

  function initRealm(args) {
    const allowed = ["realm", "gold", "food", "troops", "terrain"];
    if (!lexer.accepts(args, allowed, allowed)) {
      return "ERR BAD_ARGS";
    }
    const name = lexer.parseName(args.realm);
    const gold = lexer.parseIntToken(args.gold);
    const food = lexer.parseIntToken(args.food);
    const garrison = lexer.parseIntToken(args.troops);
    const terrain = lexer.parseTerrain(args.terrain);
    if (name === null || gold === null || food === null || garrison === null || terrain === null) {
      return "ERR BAD_ARGS";
    }
    if (registry.findRealm(name) !== undefined) {
      return "ERR DUP_REALM";
    }
    if (registry.realms.length >= domain.MAX_REALMS) {
      return "ERR LIMIT";
    }
    registry.addRealm(domain.createRealm(name, gold, food, garrison, terrain));
    return `OK INIT realm=${name} step=${commit()}`;
  }

  function recruit(args) {
    const allowed = ["realm", "army", "troops", "terrain"];
    if (!lexer.accepts(args, allowed, allowed)) {
      return "ERR BAD_ARGS";
    }
    const name = lexer.parseName(args.realm);
    const ident = lexer.parseName(args.army);
    const troops = lexer.parseIntToken(args.troops);
    const terrain = lexer.parseTerrain(args.terrain);
    if (name === null || ident === null || troops === null || terrain === null) {
      return "ERR BAD_ARGS";
    }
    if (troops < 1 || troops > domain.MAX_RECRUIT) {
      return "ERR BAD_ARGS";
    }
    const realm = registry.findRealm(name);
    if (realm === undefined) {
      return "ERR NOT_FOUND";
    }
    if (realm.status !== domain.ACTIVE) {
      return "ERR INACTIVE";
    }
    if (registry.findArmy(ident) !== undefined) {
      return "ERR DUP_ARMY";
    }
    if (registry.countRealmArmies(name) >= domain.MAX_ARMIES_PER_REALM) {
      return "ERR LIMIT";
    }
    const costGold = troops * 2;
    const costFood = troops;
    if (realm.gold < costGold || realm.food < costFood) {
      return "ERR RESOURCE";
    }
    realm.gold -= costGold;
    realm.food -= costFood;
    registry.addArmy(domain.createArmy(ident, name, troops, terrain));
    return `OK RECRUIT army=${ident} realm=${name} troops=${troops} cost_gold=${costGold} cost_food=${costFood} step=${commit()}`;
  }

  function march(args) {
    const allowed = ["army", "target"];
    if (!lexer.accepts(args, allowed, allowed)) {
      return "ERR BAD_ARGS";
    }
    const ident = lexer.parseName(args.army);
    const targetName = lexer.parseName(args.target);
    if (ident === null || targetName === null) {
      return "ERR BAD_ARGS";
    }
    const army = registry.findArmy(ident);
    const target = registry.findRealm(targetName);
    if (army === undefined || target === undefined) {
      return "ERR NOT_FOUND";
    }
    if (army.status === domain.DESTROYED) {
      return "ERR DESTROYED";
    }
    const attacker = registry.findRealm(army.realm);
    if (attacker === undefined || attacker.status !== domain.ACTIVE) {
      return "ERR INACTIVE";
    }
    if (targetName === army.realm) {
      return "ERR OWN_TARGET";
    }
    if (target.status !== domain.ACTIVE) {
      return "ERR CONQUERED";
    }
    const battle = domain.resolveBattle(army, target);
    army.troops = battle.survivors;
    if (battle.survivors === 0) {
      army.status = domain.DESTROYED;
    }
    if (battle.victory) {
      attacker.conquered += 1;
      attacker.gold += battle.lootGold;
      attacker.food += battle.lootFood;
      target.gold -= battle.lootGold;
      target.food -= battle.lootFood;
      target.garrison = 0;
      target.status = domain.CONQUERED;
    } else {
      target.garrison -= battle.defenderLosses;
    }
    const result = battle.victory ? "VICTORY" : "DEFEAT";
    return `OK MARCH army=${ident} result=${result} attack=${battle.attack} defense=${battle.defence} losses=${battle.losses} survivors=${battle.survivors} target=${targetName} step=${commit()}`;
  }

  function rollback(args) {
    if (!lexer.accepts(args, ["step"], ["step"])) {
      return "ERR BAD_ARGS";
    }
    const target = lexer.parseIntToken(args.step);
    if (target === null) {
      return "ERR BAD_ARGS";
    }
    if (target > journal.currentStep()) {
      return "ERR STEP_RANGE";
    }
    const state = journal.restore(target);
    if (state === null) {
      return "ERR STEP_RANGE";
    }
    registry.restore(state);
    return `OK ROLLBACK step=${target} realms=${registry.realms.length} armies=${registry.armies.length}`;
  }

  return { initRealm, recruit, march, rollback };
}

module.exports = { createOperations };
