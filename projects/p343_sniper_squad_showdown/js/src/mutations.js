"use strict";

const parser = require("./parser");
const store = require("./store");

const ALERT_LIMIT = 12;

function cmdInit(state, toks) {
  if (toks.length !== 4) {
    return ["ERR SYNTAX"];
  }
  if (!parser.isMission(toks[1])) {
    return ["ERR DOMAIN"];
  }
  const diff = parser.parseRange(toks[2], 1, 5);
  const limit = parser.parseRange(toks[3], 1, 10000);
  if (!diff.ok || !limit.ok) {
    return ["ERR DOMAIN"];
  }
  const fresh = store.newState();
  fresh.mission = toks[1];
  fresh.difficulty = diff.value;
  fresh.tick_limit = limit.value;
  fresh.status = "ACTIVE";
  Object.assign(state, fresh);
  return ["OK INIT " + toks[1] + " " + diff.value + " " + limit.value];
}

function cmdRecruit(state, toks) {
  if (state.status === "IDLE") {
    return ["ERR STATE"];
  }
  if (toks.length !== 6) {
    return ["ERR SYNTAX"];
  }
  if (!parser.isIdent(toks[1])) {
    return ["ERR DOMAIN"];
  }
  if (!parser.inSet(toks[3], parser.RIFLES)) {
    return ["ERR DOMAIN"];
  }
  const skill = parser.parseRange(toks[2], 1, 100);
  const px = parser.parseRange(toks[4], 0, 999);
  const py = parser.parseRange(toks[5], 0, 999);
  if (!skill.ok || !px.ok || !py.ok) {
    return ["ERR DOMAIN"];
  }
  if (store.findSniper(state, toks[1]) !== null) {
    return ["ERR DUP"];
  }
  const rec = store.makeSniper(toks[1], skill.value, toks[3], px.value, py.value);
  if (!store.addSniper(state, rec)) {
    return ["ERR LIMIT"];
  }
  return ["OK RECRUIT " + toks[1] + " " + toks[3]];
}

function cmdTarget(state, toks) {
  if (state.status === "IDLE") {
    return ["ERR STATE"];
  }
  if (toks.length !== 6) {
    return ["ERR SYNTAX"];
  }
  if (!parser.isIdent(toks[1])) {
    return ["ERR DOMAIN"];
  }
  const px = parser.parseRange(toks[2], 0, 999);
  const py = parser.parseRange(toks[3], 0, 999);
  const value = parser.parseRange(toks[4], 1, 10000);
  const armor = parser.parseRange(toks[5], 0, 100);
  if (!px.ok || !py.ok || !value.ok || !armor.ok) {
    return ["ERR DOMAIN"];
  }
  if (store.findTarget(state, toks[1]) !== null) {
    return ["ERR DUP"];
  }
  const rec = store.makeTarget(toks[1], px.value, py.value, value.value, armor.value);
  if (!store.addTarget(state, rec)) {
    return ["ERR LIMIT"];
  }
  return ["OK TARGET " + toks[1]];
}

function distance(sniper, target) {
  let dx = sniper.x - target.x;
  if (dx < 0) {
    dx = -dx;
  }
  let dy = sniper.y - target.y;
  if (dy < 0) {
    dy = -dy;
  }
  return dx + dy;
}

function computePrep(sniper, target, approach) {
  let prep = store.RIFLE_PREP[sniper.rifle];
  if (approach === "STEALTH") {
    prep += 1;
  }
  prep += Math.floor(distance(sniper, target) / 200);
  if (prep > 9) {
    prep = 9;
  }
  return prep;
}

function cmdPlan(state, toks) {
  if (state.status !== "ACTIVE") {
    return ["ERR STATE"];
  }
  if (toks.length !== 4) {
    return ["ERR SYNTAX"];
  }
  if (!parser.inSet(toks[3], parser.APPROACHES)) {
    return ["ERR DOMAIN"];
  }
  const sniper = store.findSniper(state, toks[1]);
  const target = store.findTarget(state, toks[2]);
  if (sniper === null || target === null) {
    return ["ERR NOTFOUND"];
  }
  if (target.state !== "ACTIVE" || sniper.status !== "READY") {
    return ["ERR STATE"];
  }
  if (sniper.ammo <= 0) {
    return ["ERR NO_AMMO"];
  }
  const prep = computePrep(sniper, target, toks[3]);
  sniper.planned = true;
  sniper.target = target.id;
  sniper.approach = toks[3];
  sniper.prep = prep;
  sniper.prep0 = prep;
  return ["OK PLAN " + sniper.id + " " + target.id + " " + prep];
}

function failMission(state, out) {
  state.status = "FAILED";
  clearPlans(state);
  for (let i = 0; i < state.targets.length; i += 1) {
    if (state.targets[i].state === "ACTIVE") {
      state.targets[i].state = "ESCAPED";
    }
  }
  out.push("STATUS FAILED");
}

function clearPlans(state) {
  for (let i = 0; i < state.snipers.length; i += 1) {
    const s = state.snipers[i];
    s.planned = false;
    s.target = "";
    s.approach = "";
    s.prep = 0;
    s.prep0 = 0;
  }
}

function resolveShot(state, sniper, out) {
  const target = store.findTarget(state, sniper.target);
  if (target === null || target.state !== "ACTIVE") {
    sniper.planned = false;
    return;
  }
  const dist = distance(sniper, target);
  const bonus = sniper.approach === "STEALTH" ? 12 : -8;
  let acc = sniper.skill * 3 + store.RIFLE_ACC[sniper.rifle] + bonus;
  acc = acc - Math.floor(dist / 40) - target.armor;
  const need = 120 + state.difficulty * 8;
  sniper.ammo -= 1;
  if (acc >= need) {
    let points = target.value;
    if (sniper.approach === "STEALTH") {
      points += Math.floor(target.value / 4);
    }
    if (sniper.prep0 <= 2) {
      points += 50;
    }
    sniper.kills += 1;
    sniper.score += points;
    target.state = "ELIMINATED";
    sniper.planned = false;
    out.push("SHOT " + sniper.id + " " + target.id + " HIT " + points);
    return;
  }
  sniper.misses += 1;
  sniper.planned = false;
  out.push("SHOT " + sniper.id + " " + target.id + " MISS " + acc + " " + need);
  const gain = sniper.approach === "ASSAULT" ? 3 : 1;
  state.alert += gain;
  out.push("ALERT " + state.alert);
  if (state.alert >= ALERT_LIMIT) {
    failMission(state, out);
  }
}

function checkMission(state, out) {
  if (state.status !== "ACTIVE") {
    return;
  }
  if (store.countTargets(state, "ACTIVE") === 0) {
    state.status = "CLEARED";
    clearPlans(state);
    out.push("STATUS CLEARED");
    return;
  }
  if (state.tick >= state.tick_limit) {
    state.status = "TIMEOUT";
    clearPlans(state);
    for (let i = 0; i < state.targets.length; i += 1) {
      if (state.targets[i].state === "ACTIVE") {
        state.targets[i].state = "ESCAPED";
      }
    }
    out.push("STATUS TIMEOUT");
  }
}

function cmdStep(state, toks) {
  if (state.status === "IDLE") {
    return ["ERR STATE"];
  }
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const count = parser.parseRange(toks[1], 1, 100);
  if (!count.ok) {
    return ["ERR DOMAIN"];
  }
  if (state.status !== "ACTIVE") {
    return ["ERR STATE"];
  }
  const out = [];
  for (let i = 0; i < count.value; i += 1) {
    if (state.status !== "ACTIVE") {
      break;
    }
    state.tick += 1;
    for (let j = 0; j < state.snipers.length; j += 1) {
      const s = state.snipers[j];
      if (!s.planned || s.status !== "READY") {
        continue;
      }
      s.prep -= 1;
      if (s.prep > 0) {
        continue;
      }
      resolveShot(state, s, out);
    }
    checkMission(state, out);
  }
  out.push("OK STEP " + count.value + " tick " + state.tick);
  return out;
}

module.exports = {
  ALERT_LIMIT,
  cmdInit,
  cmdRecruit,
  cmdTarget,
  cmdPlan,
  cmdStep,
  computePrep,
  distance,
  clearPlans,
  resolveShot,
  checkMission,
};
