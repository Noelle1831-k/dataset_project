"use strict";

const { parseInteger, terrainName, validEmpireName } = require("./parser");
const { NEUTRAL } = require("./store");

function ownerLabel(game, owner) {
  if (owner === NEUTRAL || owner < 0 || owner >= game.empires.length) {
    return "neutral";
  }
  return game.empires[owner].name;
}

function census(game) {
  let owned = 0;
  let neutral = 0;
  let water = 0;
  for (const terr of game.territories) {
    if (terr.terrain === 4) {
      water += 1;
    } else if (terr.owner === NEUTRAL) {
      neutral += 1;
    } else {
      owned += 1;
    }
  }
  return { owned, neutral, water };
}

function queryEmpire(game, name) {
  if (!validEmpireName(name)) {
    return ["ERR ARG"];
  }
  const idx = game.findEmpire(name);
  if (idx < 0) {
    return ["ERR EMPIRE"];
  }
  const emp = game.empires[idx];
  const count = game.ownedCount(idx);
  const troops = game.ownedTroops(idx);
  const lines = [`EMPIRE ${emp.name} gold=${emp.gold} terr=${count} troops=${troops}`];
  for (const terr of game.territories) {
    if (terr.owner !== idx) {
      continue;
    }
    lines.push(`T ${terr.tid} ${terrainName(terr.terrain)} ${terr.troops} ${terr.income}`);
  }
  return lines;
}

function queryTerr(game, tidText) {
  const tid = parseInteger(tidText);
  if (tid === null) {
    return ["ERR ARG"];
  }
  if (tid < 1 || tid > game.count) {
    return ["ERR TERR"];
  }
  const terr = game.territories[tid - 1];
  const label = ownerLabel(game, terr.owner);
  return [`TERR ${terr.tid} ${terrainName(terr.terrain)} ${label} ${terr.troops} ${terr.income} ${terr.defense} adj=${terr.neighbors.length}`];
}

function queryMap(game) {
  const counts = census(game);
  const lines = [`MAP terr=${game.count} owned=${counts.owned} neutral=${counts.neutral} water=${counts.water}`];
  for (const terr of game.territories) {
    lines.push(`T ${terr.tid} ${terrainName(terr.terrain)} ${ownerLabel(game, terr.owner)} ${terr.troops}`);
  }
  return lines;
}

function query(game, args) {
  if (args.length < 1) {
    return ["ERR SYNTAX"];
  }
  if (!game.ready) {
    return ["ERR INIT"];
  }
  const sub = args[0].toUpperCase();
  if (sub === "EMPIRE") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    return queryEmpire(game, args[1]);
  }
  if (sub === "TERR") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    return queryTerr(game, args[1]);
  }
  if (sub === "MAP") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return queryMap(game);
  }
  return ["ERR ARG"];
}

module.exports = { census, ownerLabel, query, queryEmpire, queryTerr, queryMap };
