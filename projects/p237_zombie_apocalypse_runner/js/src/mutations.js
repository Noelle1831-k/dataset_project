"use strict";

const { ParseError, parseAction, parseId, parseZone, requireTokens } = require("./parser");
const { CHARS } = require("./store");

function totalScore(world) {
  let total = 0;
  for (const s of world.survivors) {
    total += s.score;
  }
  return total;
}

function cmdInit(world, tokens) {
  requireTokens(tokens, 4);
  const sid = parseId(tokens[1]);
  const char = tokens[2].toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(CHARS, char)) {
    throw new ParseError("CHAR");
  }
  const zone = parseZone(tokens[3]);
  const survivor = world.create(sid, char, zone);
  return "OK " + survivor.sid + " " + survivor.zone + " " +
    survivor.hp + " " + survivor.stam;
}

function cmdMove(world, tokens) {
  requireTokens(tokens, 3);
  const sid = parseId(tokens[1]);
  const zone = parseZone(tokens[2]);
  const s = world.find(sid);
  if (!s.alive) {
    throw new ParseError("DEAD");
  }
  const dz = Math.abs(zone - s.zone);
  if (dz > 3) {
    throw new ParseError("RANGE");
  }
  let cost = 0;
  if (dz === 0) {
    cost = 2;
  } else if (s.char === "RUNNER") {
    cost = dz * 3 + 5;
  } else {
    cost = dz * 4 + 8;
  }
  if (s.stam < cost) {
    throw new ParseError("STAM");
  }
  s.stam -= cost;
  s.zone = zone;
  const found = (zone * 7 + world.tick * 3) % 9 + 1;
  s.supply += found;
  const threat = world.threat[zone];
  if (threat > s.deff + 3) {
    s.takeDamage(Math.floor((threat - s.deff) / 3));
  }
  return "MOVE " + s.sid + " " + s.zone + " " + s.stam + " " +
    s.hp + " " + s.supply;
}

function resolveAttack(world, s) {
  const threat = world.threat[s.zone];
  const power = s.atk + Math.floor(s.supply / 10) + (world.tick % 3);
  if (power >= threat) {
    s.score += threat * 8 + 20;
    s.supply += 4;
    world.threat[s.zone] = Math.floor(threat / 2);
  } else {
    s.takeDamage(threat - power);
    s.score += 4;
    world.threat[s.zone] = threat + 2;
  }
  return world.threat[s.zone];
}

function cmdAct(world, tokens) {
  requireTokens(tokens, 3);
  const sid = parseId(tokens[1]);
  const action = parseAction(tokens[2]);
  const s = world.find(sid);
  if (!s.alive) {
    throw new ParseError("DEAD");
  }
  if (action === "ATTACK") {
    s.spend(10);
    resolveAttack(world, s);
  } else if (action === "EVADE") {
    s.spend(12);
    world.threat[s.zone] = Math.floor(world.threat[s.zone] / 2);
    s.score += 3;
    if (s.char === "RUNNER") {
      s.score += 2;
    }
  } else if (action === "SCAVENGE") {
    s.spend(6);
    let gain = (s.zone * 11 + world.tick * 7) % 13 + 2;
    if (s.char === "SCOUT") {
      gain = gain * 2;
    }
    s.supply += gain;
    s.score += 1;
  } else if (action === "REST") {
    s.regen(15);
    if (s.supply > 0) {
      s.supply -= 1;
      s.heal(2);
    }
  }
  return "ACT " + s.sid + " " + action + " " + s.score + " " + s.hp +
    " " + s.supply + " " + world.threat[s.zone];
}

function cmdStep(world, tokens) {
  requireTokens(tokens, 1);
  world.tick += 1;
  for (const s of world.survivors) {
    if (!s.alive) {
      continue;
    }
    s.regen(6);
    world.threat[s.zone] += (world.tick % 4) + 1;
    if (world.threat[s.zone] > s.deff) {
      s.takeDamage(Math.floor((world.threat[s.zone] - s.deff) / 4));
    }
    if (s.supply > 0) {
      s.supply -= Math.floor(s.supply / 20);
    }
  }
  return "TICK " + world.tick + " " + world.aliveCount() + " " + totalScore(world);
}

function cmdExtract(world, tokens) {
  requireTokens(tokens, 2);
  const sid = parseId(tokens[1]);
  const s = world.find(sid);
  if (!s.alive) {
    throw new ParseError("DEAD");
  }
  world.remove(sid);
  world.escaped += s.score;
  return "EXTRACT " + sid + " " + s.score + " " + world.escaped;
}

module.exports = { totalScore, cmdInit, cmdMove, cmdAct, cmdStep, cmdExtract };
