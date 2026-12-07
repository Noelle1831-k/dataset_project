"use strict";

const { clamp, parseInteger, validEmpireName } = require("./parser");
const history = require("./history");
const store = require("./store");

function init(game, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const count = parseInteger(args[0]);
  if (count === null) {
    return ["ERR ARG"];
  }
  if (count < 1 || count > store.MAX_TERRITORIES) {
    return ["ERR RANGE"];
  }
  game.reset(count);
  history.clear(game);
  return [`OK INIT ${count}`];
}

function claim(game, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const name = args[0];
  if (!validEmpireName(name)) {
    return ["ERR ARG"];
  }
  const tid = parseInteger(args[1]);
  const troops = parseInteger(args[2]);
  if (tid === null || troops === null) {
    return ["ERR ARG"];
  }
  if (!game.ready) {
    return ["ERR INIT"];
  }
  if (tid < 1 || tid > game.count) {
    return ["ERR TERR"];
  }
  if (troops < 1 || troops > 99) {
    return ["ERR RANGE"];
  }
  const terr = game.territories[tid - 1];
  if (terr.terrain === 4) {
    return ["ERR TERRAIN"];
  }
  if (terr.owner !== store.NEUTRAL) {
    return ["ERR OWNED"];
  }
  let idx = game.findEmpire(name);
  const gold = idx >= 0 ? game.empires[idx].gold : 20;
  const cost = troops + 2 * terr.defense;
  if (gold < cost) {
    return ["ERR GOLD"];
  }
  if (idx < 0) {
    if (game.empires.length >= store.MAX_EMPIRES) {
      return ["ERR RANGE"];
    }
    idx = game.createEmpire(name);
  }
  history.push(game);
  game.empires[idx].gold -= cost;
  terr.owner = idx;
  terr.troops = troops;
  return [`OK CLAIM ${name} T${tid} cost=${cost} gold=${game.empires[idx].gold} troops=${troops}`];
}

function move(game, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const name = args[0];
  if (!validEmpireName(name)) {
    return ["ERR ARG"];
  }
  const srcId = parseInteger(args[1]);
  const dstId = parseInteger(args[2]);
  const troops = parseInteger(args[3]);
  if (srcId === null || dstId === null || troops === null) {
    return ["ERR ARG"];
  }
  if (!game.ready) {
    return ["ERR INIT"];
  }
  const idx = game.findEmpire(name);
  if (idx < 0) {
    return ["ERR EMPIRE"];
  }
  if (srcId < 1 || srcId > game.count || dstId < 1 || dstId > game.count) {
    return ["ERR TERR"];
  }
  const src = game.territories[srcId - 1];
  const dst = game.territories[dstId - 1];
  if (src.owner !== idx) {
    return ["ERR OWNER"];
  }
  if (troops < 1 || troops > src.troops) {
    return ["ERR TROOPS"];
  }
  if (srcId === dstId || !store.adjacent(game, srcId, dstId)) {
    return ["ERR ADJ"];
  }
  if (dst.terrain === 4) {
    return ["ERR TERRAIN"];
  }
  history.push(game);
  src.troops -= troops;
  if (dst.owner === store.NEUTRAL) {
    dst.owner = idx;
    dst.troops = troops;
    return [`OK MOVE ${name} T${srcId} T${dstId} kind=OCCUPY troops=${troops}`];
  }
  if (dst.owner === idx) {
    dst.troops = clamp(dst.troops + troops, 0, store.MAX_TROOPS);
    return [`OK MOVE ${name} T${srcId} T${dstId} kind=REINFORCE troops=${troops}`];
  }
  const defense = dst.troops + 2 * dst.defense;
  if (troops > defense) {
    let survivors = troops - defense;
    dst.owner = idx;
    dst.troops = clamp(survivors, 1, store.MAX_TROOPS);
    return [`OK COMBAT ${name} T${srcId} T${dstId} result=WIN survivors=${dst.troops}`];
  }
  dst.troops = Math.max(1, dst.troops - Math.floor(troops / 2));
  return [`OK COMBAT ${name} T${srcId} T${dstId} result=LOSE defender=${dst.troops}`];
}

function tick(game, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const turns = parseInteger(args[0]);
  if (turns === null) {
    return ["ERR ARG"];
  }
  if (!game.ready) {
    return ["ERR INIT"];
  }
  if (turns < 1 || turns > 500) {
    return ["ERR RANGE"];
  }
  for (let step = 0; step < turns; step += 1) {
    history.push(game);
    game.tick += 1;
    for (let idx = 0; idx < game.empires.length; idx += 1) {
      const emp = game.empires[idx];
      const owned = game.territories.filter((terr) => terr.owner === idx);
      let income = 0;
      for (const terr of owned) {
        income += terr.income;
      }
      emp.gold += income;
      for (const terr of owned) {
        const growth = 1 + Math.floor(terr.income / 3);
        terr.troops = clamp(terr.troops + growth, 0, store.MAX_TROOPS);
      }
    }
  }
  return [`OK TICK turns=${turns} tick=${game.tick}`];
}

function undo(game, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const steps = parseInteger(args[0]);
  if (steps === null) {
    return ["ERR ARG"];
  }
  if (!game.ready) {
    return ["ERR INIT"];
  }
  if (steps < 1 || steps > 500) {
    return ["ERR RANGE"];
  }
  if (!history.undo(game, steps)) {
    return ["ERR UNDO"];
  }
  return [`OK UNDO steps=${steps} tick=${game.tick}`];
}

module.exports = { init, claim, move, tick, undo };
