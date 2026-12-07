"use strict";

const lex = require("./parser");
const arena = require("./store");

function record(hist, st) {
  hist.push(st.snapshot());
}

function doInit(st, hist, toks) {
  if (toks.length !== 3) {
    return [lex.err("ARGS")];
  }
  const mode = lex.parseMode(toks[1]);
  if (!mode.ok) {
    return [lex.err("MODE")];
  }
  const budget = lex.parseInteger(toks[2], 1, 10000);
  if (!budget.ok) {
    return [lex.err("RANGE")];
  }
  record(hist, st);
  st.reset();
  st.mode = mode.value;
  st.budget = budget.value;
  return ["OK INIT " + mode.value + " " + budget.value];
}

function doAdd(st, hist, toks) {
  if (toks.length !== 7) {
    return [lex.err("ARGS")];
  }
  const fid = lex.parseId(toks[1]);
  if (!fid.ok) {
    return [lex.err("RANGE")];
  }
  const team = lex.parseTeam(toks[2]);
  if (!team.ok) {
    return [lex.err("TEAM")];
  }
  const hp = lex.parseInteger(toks[3], 1, arena.MAX_HP);
  const atk = lex.parseInteger(toks[4], 0, 999);
  const armor = lex.parseInteger(toks[5], 0, 999);
  const speed = lex.parseInteger(toks[6], 1, 999);
  if (!hp.ok || !atk.ok || !armor.ok || !speed.ok) {
    return [lex.err("RANGE")];
  }
  if (st.find(fid.value) !== null) {
    return [lex.err("DUP_ID")];
  }
  if (st.fighters.length >= arena.CAPACITY) {
    return [lex.err("CAPACITY")];
  }
  record(hist, st);
  st.append(new arena.Fighter(fid.value, team.value, hp.value, atk.value, armor.value, speed.value));
  return ["OK ADD " + fid.value];
}

function actGuard(st, hist, unit) {
  if (!unit.alive()) {
    return [lex.err("DEAD")];
  }
  if (unit.guards !== 0) {
    return [lex.err("ACTION")];
  }
  record(hist, st);
  unit.guards = 1;
  unit.score += 5;
  return ["OK GUARD " + unit.id];
}

function actMove(st, hist, unit, zone) {
  if (!unit.alive()) {
    return [lex.err("DEAD")];
  }
  record(hist, st);
  if (unit.zone !== zone) {
    unit.zone = zone;
    unit.score += 20;
  }
  return ["MOVE " + unit.id + " " + zone];
}

function actStrike(st, hist, unit, targetText) {
  if (!unit.alive()) {
    return [lex.err("DEAD")];
  }
  const tid = lex.parseId(targetText);
  if (!tid.ok) {
    return [lex.err("RANGE")];
  }
  if (tid.value === unit.id) {
    return [lex.err("TARGET")];
  }
  const target = st.find(tid.value);
  if (target === null || !target.alive()) {
    return [lex.err("TARGET")];
  }
  record(hist, st);
  let damage = unit.atk + Math.floor(unit.speed / 4) - target.armor;
  if (damage < 1) {
    damage = 1;
  }
  if (target.guards !== 0) {
    damage = Math.floor(damage / 2);
    if (damage < 1) {
      damage = 1;
    }
    target.guards = 0;
  }
  target.hp -= damage;
  if (target.hp < 0) {
    target.hp = 0;
  }
  st.totalDmg += damage;
  unit.score += damage;
  if (target.hp === 0) {
    unit.score += 100;
    unit.elims += 1;
  }
  return ["HIT " + unit.id + " " + target.id + " " + damage + " " + target.hp];
}

function doAct(st, hist, toks) {
  if (toks.length < 3) {
    return [lex.err("ARGS")];
  }
  const fid = lex.parseId(toks[1]);
  if (!fid.ok) {
    return [lex.err("RANGE")];
  }
  const unit = st.find(fid.value);
  if (unit === null) {
    return [lex.err("NO_ID")];
  }
  const action = lex.upperWord(toks[2]);
  if (action === "GUARD") {
    if (toks.length !== 3) {
      return [lex.err("ARGS")];
    }
    return actGuard(st, hist, unit);
  }
  if (action === "MOVE") {
    if (toks.length !== 4) {
      return [lex.err("ARGS")];
    }
    const zone = lex.parseInteger(toks[3], 1, arena.FLAG_ZONE);
    if (!zone.ok) {
      return [lex.err("RANGE")];
    }
    return actMove(st, hist, unit, zone.value);
  }
  if (action === "STRIKE") {
    if (toks.length !== 4) {
      return [lex.err("ARGS")];
    }
    return actStrike(st, hist, unit, toks[3]);
  }
  return [lex.err("ACTION")];
}

function doTick(st, hist, toks) {
  if (toks.length > 2) {
    return [lex.err("ARGS")];
  }
  let count = 1;
  if (toks.length === 2) {
    const parsed = lex.parseInteger(toks[1], 1, 1000);
    if (!parsed.ok) {
      return [lex.err("RANGE")];
    }
    count = parsed.value;
  }
  if (st.tick + count > st.budget) {
    return [lex.err("BUDGET")];
  }
  record(hist, st);
  const lines = [];
  for (let step = 0; step < count; step += 1) {
    st.tick += 1;
    for (const unit of st.fighters) {
      unit.guards = 0;
      if (unit.alive() && unit.hp < unit.maxhp && st.tick % 3 === 0) {
        unit.hp += 1;
      }
    }
    st.flag = 0;
    if (st.mode === "CTF") {
      const holders = st.fighters.filter((unit) => unit.alive() && unit.zone === arena.FLAG_ZONE);
      if (holders.length === 1) {
        const team = holders[0].team;
        st.flag = holders[0].id;
        if (team === "RED") {
          st.redCaps += 1;
        } else {
          st.blueCaps += 1;
        }
        for (const unit of st.fighters) {
          if (unit.alive() && unit.team === team) {
            unit.score += 50;
          }
        }
      }
    }
    const flagText = st.flag > 0 ? String(st.flag) : "-";
    lines.push("TICK " + st.tick + " " + st.aliveCount("RED") + " " + st.aliveCount("BLUE") + " " + flagText);
  }
  return lines;
}

module.exports = { doInit, doAdd, doAct, doTick };
