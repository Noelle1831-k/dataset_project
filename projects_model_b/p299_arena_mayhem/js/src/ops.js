"use strict";

const {
  ALIVE,
  MAX_ARMOR,
  MAX_ATK,
  MAX_PLAYERS,
  TEAMS,
  WEAPON_NAMES,
  createPlayer,
  markDowned,
} = require("./domain");
const {
  ProtocolError,
  ensureOptions,
  readChoice,
  readInt,
  validName,
} = require("./lexer");

function createOperations(registry, journal) {
  let tick = 0;

  function resolveLiving(id) {
    const player = registry.get(id);
    if (player === undefined) throw new ProtocolError("NOT_FOUND");
    if (player.status !== ALIVE) throw new ProtocolError("STATE");
    return player;
  }

  function applyCommit(label) {
    journal.push(registry.snapshot(), tick, label);
    tick += 1;
  }

  function register(opts) {
    ensureOptions(opts, ["id", "name", "team", "weapon"], ["id", "name", "team", "weapon"]);
    const id = readInt(opts, "id", 1, 999);
    const name = opts.name;
    const team = readChoice(opts, "team", TEAMS);
    const weapon = readChoice(opts, "weapon", WEAPON_NAMES);
    if (!validName(name)) throw new ProtocolError("ARG");
    if (registry.count() >= MAX_PLAYERS) throw new ProtocolError("FULL");
    if (registry.containsId(id) || registry.containsName(name)) {
      throw new ProtocolError("EXISTS");
    }
    journal.push(registry.snapshot(), tick, "REGISTER");
    registry.add(createPlayer(id, name, team, weapon));
    return `OK REGISTER id=${id} name=${name} tick=${tick} players=${registry.count()}`;
  }

  function fire(actor, id, opts) {
    ensureOptions(opts, ["id", "action", "target"], ["id", "action", "target"]);
    const targetId = readInt(opts, "target", 1, 999);
    if (targetId === id) throw new ProtocolError("TARGET");
    const target = registry.get(targetId);
    if (target === undefined) throw new ProtocolError("NOT_FOUND");
    if (target.status !== ALIVE) throw new ProtocolError("STATE");
    const damage = Math.max(1, actor.atk - target.armor);
    applyCommit("ACT_FIRE");
    target.hp -= damage;
    let downed = 0;
    if (target.hp <= 0) {
      markDowned(target);
      downed = 1;
      actor.score += 300;
      actor.kills += 1;
      actor.credits += 40;
    }
    actor.score += damage * 10;
    actor.credits += damage * 2;
    return `OK ACT id=${id} action=fire target=${targetId} damage=${damage} ` +
      `target_hp=${target.hp} downed=${downed} tick=${tick} score=${actor.score}`;
  }

  function act(opts) {
    ensureOptions(opts, ["id", "action", "target", "amount"], ["id", "action"]);
    const id = readInt(opts, "id", 1, 999);
    const action = readChoice(opts, "action", ["fire", "heal", "guard"]);
    const actor = resolveLiving(id);
    if (action === "fire") return fire(actor, id, opts);
    ensureOptions(opts, ["id", "action", "amount"], ["id", "action", "amount"]);
    const amount = readInt(opts, "amount", 1, 30);
    if (action === "heal") {
      const healed = Math.min(amount, actor.maxHp - actor.hp);
      applyCommit("ACT_HEAL");
      actor.hp += healed;
      return `OK ACT id=${id} action=heal amount=${amount} healed=${healed} ` +
        `hp=${actor.hp} tick=${tick}`;
    }
    if (amount > 10) throw new ProtocolError("RANGE");
    if (actor.armor + amount > MAX_ARMOR) throw new ProtocolError("LIMIT");
    applyCommit("ACT_GUARD");
    actor.armor += amount;
    return `OK ACT id=${id} action=guard amount=${amount} armor=${actor.armor} tick=${tick}`;
  }

  function upgrade(opts) {
    ensureOptions(opts, ["id", "stat", "amount"], ["id", "stat", "amount"]);
    const id = readInt(opts, "id", 1, 999);
    const stat = readChoice(opts, "stat", ["atk", "armor"]);
    const amount = readInt(opts, "amount", 1, 10);
    const actor = resolveLiving(id);
    const cost = amount * 12;
    if (actor.credits < cost) throw new ProtocolError("FUNDS");
    const ceiling = stat === "atk" ? MAX_ATK : MAX_ARMOR;
    const current = stat === "atk" ? actor.atk : actor.armor;
    if (current + amount > ceiling) throw new ProtocolError("LIMIT");
    applyCommit("UPGRADE");
    actor.credits -= cost;
    if (stat === "atk") {
      actor.atk += amount;
    } else {
      actor.armor += amount;
    }
    return `OK UPGRADE id=${id} stat=${stat} amount=${amount} ` +
      `value=${stat === "atk" ? actor.atk : actor.armor} cost=${cost} ` +
      `credits=${actor.credits} tick=${tick}`;
  }

  function rollback(opts) {
    ensureOptions(opts, ["steps"], ["steps"]);
    const steps = readInt(opts, "steps", 1, 20);
    const frame = journal.rollback(steps);
    registry.restore(frame.roster);
    tick = frame.tick;
    return `OK ROLLBACK steps=${steps} tick=${tick} players=${registry.count()}`;
  }

  function getTick() {
    return tick;
  }

  return { register, act, upgrade, rollback, getTick };
}

module.exports = { createOperations };
