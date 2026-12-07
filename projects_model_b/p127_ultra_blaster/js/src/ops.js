/* Stateful command policies and response rendering. */
"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createEngine() {
  let active = false;
  let world = {};
  const registry = createRegistry();
  const journal = createJournal();

  function isActive() {
    return active;
  }

  function getWorld() {
    return world;
  }

  function requireRun() {
    if (!active) {
      throw new lexer.LexError("ERR STATE");
    }
  }

  function init(args) {
    lexer.noExtraArgs(args, ["callsign", "weapon", "hull", "shield", "energy", "credits"]);
    const callsign = lexer.stringArg(args, "callsign", "ACE");
    if (!domain.validIdentifier(callsign)) {
      throw new lexer.LexError("ERR ARG callsign");
    }
    const weapon = lexer.choiceArg(args, "weapon", "mk1", Object.keys(domain.WEAPON_FACTORS));
    const hull = lexer.intArg(args, "hull", 100, 1, domain.HULL_CAP);
    const shield = lexer.intArg(args, "shield", 100, 0, domain.SHIELD_CAP);
    const energy = lexer.intArg(args, "energy", 100, 0, domain.ENERGY_CAP);
    const credits = lexer.intArg(args, "credits", 100, 0, 1000);
    world = domain.buildWorld(callsign, weapon, hull, shield, energy, credits);
    registry.reset();
    journal.clear();
    active = true;
    return "OK INIT callsign=" + callsign + " weapon=" + weapon + " hull=" + hull
      + " shield=" + shield + " energy=" + energy + " credits=" + credits + " total=0";
  }

  function deploy(args) {
    requireRun();
    lexer.noExtraArgs(args, ["id", "hull", "threat", "bounty"]);
    const identifier = lexer.stringArg(args, "id", "E1");
    if (!domain.validIdentifier(identifier)) {
      throw new lexer.LexError("ERR ARG id");
    }
    const hull = lexer.intArg(args, "hull", 40, 1, 1000);
    const threat = lexer.intArg(args, "threat", 1, 0, 5);
    const bounty = lexer.intArg(args, "bounty", 10, 0, 500);
    if (registry.contains(identifier)) {
      throw new lexer.LexError("ERR EXISTS");
    }
    journal.record(world, registry.ordered());
    registry.add(domain.buildEnemy(identifier, hull, threat, bounty));
    return "OK DEPLOY id=" + identifier + " hull=" + hull + " threat=" + threat
      + " bounty=" + bounty + " total=" + registry.size();
  }

  function fire(args) {
    requireRun();
    if (world.gameover) {
      throw new lexer.LexError("ERR STATE");
    }
    lexer.noExtraArgs(args, ["target", "power"]);
    const target = lexer.stringArg(args, "target", "");
    if (!domain.validIdentifier(target)) {
      throw new lexer.LexError("ERR ARG target");
    }
    const power = lexer.intArg(args, "power", 1, 1, 9);
    const enemy = registry.get(target);
    if (!enemy) {
      throw new lexer.LexError("ERR NOTFOUND");
    }
    if (enemy.hull <= 0) {
      throw new lexer.LexError("ERR TARGET");
    }
    const cost = power * 4;
    if (world.energy < cost) {
      throw new lexer.LexError("ERR ENERGY");
    }
    const damage = power * domain.WEAPON_FACTORS[world.weapon];
    journal.record(world, registry.ordered());
    const before = enemy.hull;
    enemy.hull = Math.max(0, before - damage);
    const destroyed = before > 0 && enemy.hull === 0 ? 1 : 0;
    if (destroyed === 1) {
      world.score += enemy.bounty + enemy.threat * 5;
      world.credits += enemy.bounty;
    }
    world.energy -= cost;
    return "OK FIRE id=" + target + " damage=" + damage + " hull=" + enemy.hull
      + " destroyed=" + destroyed + " score=" + world.score + " energy=" + world.energy
      + " credits=" + world.credits;
  }

  function boost(args) {
    requireRun();
    if (world.gameover) {
      throw new lexer.LexError("ERR STATE");
    }
    lexer.noExtraArgs(args, ["kind", "amount"]);
    const kind = lexer.choiceArg(args, "kind", "shield", ["shield", "energy", "hull"]);
    const amount = lexer.intArg(args, "amount", 10, 1, 100);
    const cost = kind === "hull" ? amount * 2 : amount;
    const cap = kind === "hull" ? domain.HULL_CAP : domain.SHIELD_CAP;
    if (world[kind] + amount > cap) {
      throw new lexer.LexError("ERR CAP");
    }
    if (world.credits < cost) {
      throw new lexer.LexError("ERR CREDITS");
    }
    journal.record(world, registry.ordered());
    world[kind] += amount;
    world.credits -= cost;
    return "OK BOOST kind=" + kind + " hull=" + world.hull + " shield=" + world.shield
      + " energy=" + world.energy + " credits=" + world.credits;
  }

  function step(args) {
    requireRun();
    if (world.gameover) {
      throw new lexer.LexError("ERR STATE");
    }
    lexer.noExtraArgs(args, ["ticks"]);
    const ticks = lexer.intArg(args, "ticks", 1, 1, 20);
    journal.record(world, registry.ordered());
    let totalDamage = 0;
    const enemies = registry.ordered();
    for (let tick = 0; tick < ticks; tick += 1) {
      world.tick += 1;
      world.energy = Math.min(domain.ENERGY_CAP, world.energy + 2);
      for (const enemy of enemies) {
        if (enemy.hull <= 0) {
          continue;
        }
        const raw = enemy.threat * 2;
        totalDamage += raw;
        const result = domain.absorbDamage(world.shield, world.hull, raw);
        world.shield = result.shield;
        world.hull = result.hull;
      }
      if (world.hull <= 0) {
        world.gameover = true;
      }
    }
    return "OK STEP ticks=" + ticks + " tick=" + world.tick + " damage=" + totalDamage
      + " hull=" + world.hull + " shield=" + world.shield + " energy=" + world.energy
      + " credits=" + world.credits + " gameover=" + (world.gameover ? 1 : 0);
  }

  function undo(args) {
    requireRun();
    lexer.noExtraArgs(args, ["count"]);
    const count = lexer.intArg(args, "count", 1, 1, 10);
    const restored = journal.rollback(count);
    if (!restored) {
      throw new lexer.LexError("ERR UNDO");
    }
    world = restored.world;
    registry.restore(restored.enemies);
    return "OK UNDO count=" + count + " tick=" + world.tick + " total=" + registry.size()
      + " score=" + world.score;
  }

  return { isActive, getWorld, registry, init, deploy, fire, boost, step, undo };
}

module.exports = { createEngine };
