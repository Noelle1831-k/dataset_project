"use strict";

const { decodeInt, decodeText, ensureArgs } = require("./lexer");
const {
  DomainError, WEAPONS, buildPlayer, playerDistance, playerScore, snapshotPlayer,
  restorePlayer,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { filterPlayers, topPlayers } = require("./search");
const { playerLine, statsLine } = require("./metrics");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  let tick = 0;
  let size = 100;
  let radius = 100;
  let initialized = false;

  function snapshot() {
    return { tick, size, radius, players: registry.allSorted().map(snapshotPlayer) };
  }

  function restore(state) {
    tick = state.tick;
    size = state.size;
    radius = state.radius;
    registry.replace(state.players.map(restorePlayer));
    initialized = true;
  }

  function requirePlayer(pid) {
    const player = registry.get(pid);
    if (!player) throw new DomainError("NOTFOUND");
    return player;
  }

  function initMatch(args) {
    ensureArgs(args, ["size", "zone"]);
    const nextSize = decodeInt(args, "size", 100);
    const zone = decodeInt(args, "zone", nextSize);
    if (nextSize < 50 || nextSize > 1000 || zone < 1 || zone > nextSize) {
      throw new DomainError("ARG");
    }
    registry.clear();
    journal.clear();
    tick = 0;
    size = nextSize;
    radius = zone;
    initialized = true;
    return `OK INIT size=${size} zone=${zone} tick=0`;
  }

  function register(args) {
    ensureArgs(args, ["id", "hp", "armor", "weapon", "team", "x", "y", "kits"]);
    if (!initialized) throw new DomainError("STATE");
    const player = buildPlayer(args, size);
    if (registry.get(player.id)) throw new DomainError("DUP");
    journal.record(snapshot());
    registry.add(player);
    return `OK REGISTER id=${player.id} hp=${player.hp} armor=${player.armor} ` +
      `weapon=${player.weapon} team=${player.team} x=${player.x} y=${player.y}`;
  }

  function act(args) {
    ensureArgs(args, ["id", "action", "dx", "dy", "target"]);
    if (!initialized) throw new DomainError("STATE");
    const pid = decodeText(args, "id", null, true);
    const player = requirePlayer(pid);
    if (player.hp <= 0) throw new DomainError("DEAD");
    const action = decodeText(args, "action", null, true);
    if (action === "move") return move(player, args);
    if (action === "attack") return attack(player, args);
    if (action === "heal") return heal(player, args);
    if (action === "retire") return retire(player, args);
    throw new DomainError("ARG");
  }

  function move(player, args) {
    ensureArgs(args, ["id", "action", "dx", "dy"]);
    const dx = decodeInt(args, "dx", 0);
    const dy = decodeInt(args, "dy", 0);
    const nx = player.x + dx;
    const ny = player.y + dy;
    if (dx === 0 && dy === 0) throw new DomainError("ARG");
    if (Math.abs(nx) > size || Math.abs(ny) > size) throw new DomainError("RANGE");
    journal.record(snapshot());
    player.x = nx;
    player.y = ny;
    tick += 1;
    return `OK ACT id=${player.id} action=move x=${nx} y=${ny} ` +
      `dist=${Math.abs(dx) + Math.abs(dy)} tick=${tick}`;
  }

  function attack(player, args) {
    ensureArgs(args, ["id", "action", "target"]);
    const targetId = decodeText(args, "target", null, true);
    const target = requirePlayer(targetId);
    if (target.id === player.id) throw new DomainError("ARG");
    if (target.hp <= 0) throw new DomainError("DEAD");
    if (player.team === target.team && player.team !== "solo") throw new DomainError("TEAM");
    const weapon = WEAPONS[player.weapon];
    const distance = playerDistance(player, target);
    journal.record(snapshot());
    tick += 1;
    if (distance > weapon.range) {
      return `OK ACT id=${player.id} action=attack target=${target.id} hit=0 ` +
        `distance=${distance} damage=0 hp=${target.hp} killed=0 tick=${tick}`;
    }
    const absorbed = Math.min(target.armor, Math.floor(weapon.damage * 35 / 100));
    const hpLoss = weapon.damage - absorbed;
    target.armor -= Math.min(target.armor, Math.floor(weapon.damage / 2));
    target.hp = Math.max(0, target.hp - hpLoss);
    let killed = 0;
    if (target.hp === 0) {
      target.deaths += 1;
      player.kills += 1;
      killed = 1;
    }
    return `OK ACT id=${player.id} action=attack target=${target.id} hit=1 ` +
      `distance=${distance} damage=${hpLoss} hp=${target.hp} killed=${killed} tick=${tick}`;
  }

  function heal(player, args) {
    ensureArgs(args, ["id", "action"]);
    if (player.kits <= 0) throw new DomainError("EMPTY");
    if (player.hp >= 150) throw new DomainError("FULL");
    journal.record(snapshot());
    player.kits -= 1;
    player.hp = Math.min(150, player.hp + 25);
    tick += 1;
    return `OK ACT id=${player.id} action=heal hp=${player.hp} kits=${player.kits} tick=${tick}`;
  }

  function retire(player, args) {
    ensureArgs(args, ["id", "action"]);
    journal.record(snapshot());
    registry.remove(player.id);
    tick += 1;
    return `OK ACT id=${player.id} action=retire removed=1 alive=${registry.alive().length} tick=${tick}`;
  }

  function zone(args) {
    ensureArgs(args, ["radius", "damage"]);
    if (!initialized) throw new DomainError("STATE");
    const nextRadius = decodeInt(args, "radius", null, true);
    const damage = decodeInt(args, "damage", 5);
    if (nextRadius < 1 || nextRadius > size || damage < 1 || damage > 50) {
      throw new DomainError("ARG");
    }
    if (nextRadius >= radius) throw new DomainError("ZONE");
    journal.record(snapshot());
    radius = nextRadius;
    tick += 1;
    let affected = 0;
    let eliminated = 0;
    for (const player of registry.allSorted()) {
      if (player.hp <= 0 || player.x * player.x + player.y * player.y <= radius * radius) continue;
      affected += 1;
      player.hp = Math.max(0, player.hp - damage);
      if (player.hp === 0) {
        player.deaths += 1;
        eliminated += 1;
      }
    }
    return `OK ZONE radius=${radius} damage=${damage} affected=${affected} ` +
      `eliminated=${eliminated} alive=${registry.alive().length} tick=${tick}`;
  }

  function rollback(args) {
    ensureArgs(args, ["steps"]);
    const steps = decodeInt(args, "steps", 1);
    if (steps < 1) throw new DomainError("RANGE");
    if (journal.count() === 0) throw new DomainError("EMPTY");
    if (steps > journal.count()) throw new DomainError("RANGE");
    const state = journal.rewind(steps);
    restore(state);
    return `OK ROLLBACK steps=${steps} tick=${tick} alive=${registry.alive().length} ` +
      `journal=${journal.count()}`;
  }

  function query(args) {
    const mode = decodeText(args, "mode", null, true);
    if (mode === "id") {
      ensureArgs(args, ["mode", "id"]);
      const player = requirePlayer(decodeText(args, "id", null, true));
      return playerLine(player, radius);
    }
    if (mode === "filter") {
      const rows = filterPlayers(registry, args, radius);
      const lines = [`OK FILTER n=${rows.length}`];
      for (const player of rows) lines.push(playerLine(player, radius));
      return lines.join("\n");
    }
    if (mode === "top") {
      const rows = topPlayers(registry, args, radius);
      const lines = [`OK TOP n=${rows.length}`];
      rows.forEach((player, index) => {
        lines.push(`RANK pos=${index + 1} id=${player.id} score=${playerScore(player, radius)} ` +
          `kills=${player.kills} hp=${player.hp}`);
      });
      return lines.join("\n");
    }
    if (mode === "stats") {
      ensureArgs(args, ["mode"]);
      return statsLine(registry, tick, radius);
    }
    throw new DomainError("ARG");
  }

  return { initMatch, register, act, zone, rollback, query };
}

module.exports = { createEngine };
