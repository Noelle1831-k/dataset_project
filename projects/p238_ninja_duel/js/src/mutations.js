const history = require("./history");
const parser = require("./parser");
const st = require("./store");

function spawnDuelist(store, hist, args) {
  if (args.length !== 6) {
    return "ERR ARGS";
  }
  const nid = args[0];
  if (!parser.validId(nid)) {
    return "ERR ARGS";
  }
  if (st.findNinja(store, nid) !== null) {
    return "ERR DUP_ID";
  }
  const duel = parser.parseDuel(args[1], store.duels);
  if (duel === null) {
    return "ERR NO_DUEL";
  }
  const hp = parser.parseIntStrict(args[2]);
  const stamina = parser.parseIntStrict(args[3]);
  const atk = parser.parseIntStrict(args[4]);
  if (hp === null || stamina === null || atk === null) {
    return "ERR ARGS";
  }
  if (hp < 1 || hp > st.MAX_HP || stamina < 1 || stamina > st.MAX_STAMINA) {
    return "ERR RANGE";
  }
  if (atk < 1 || atk > st.MAX_ATK) {
    return "ERR RANGE";
  }
  const stance = parser.parseStance(args[5]);
  if (stance === null) {
    return "ERR STANCE";
  }
  if (st.count(store) >= st.MAX_NINJAS) {
    return "ERR FULL";
  }
  history.record(hist, store);
  const ninja = st.createNinja(nid, duel, hp, stamina, atk, stance, store.seq);
  st.addNinja(store, ninja);
  return "OK SPAWN " + nid + " " + hp + " " + stamina + " " + atk + " " + stance;
}

function moveDuelist(store, hist, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const ninja = st.findNinja(store, args[0]);
  if (ninja === null) {
    return "ERR NO_NINJA";
  }
  const dx = parser.parseIntStrict(args[1]);
  const dy = parser.parseIntStrict(args[2]);
  if (dx === null || dy === null) {
    return "ERR ARGS";
  }
  if (ninja.stamina < 3) {
    return "ERR STAMINA";
  }
  const nx = ninja.x + dx;
  const ny = ninja.y + dy;
  if (nx < 0 || nx >= st.GRID || ny < 0 || ny >= st.GRID) {
    return "ERR BOUNDS";
  }
  history.record(hist, store);
  ninja.x = nx;
  ninja.y = ny;
  ninja.stamina -= 3;
  return "OK MOVE " + ninja.nid + " " + nx + " " + ny + " " + ninja.stamina;
}

function strikeTarget(store, hist, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const attacker = st.findNinja(store, args[0]);
  const target = st.findNinja(store, args[1]);
  if (attacker === null || target === null) {
    return "ERR NO_NINJA";
  }
  if (attacker.nid === target.nid) {
    return "ERR SELF";
  }
  if (attacker.hp <= 0 || target.hp <= 0) {
    return "ERR DOWN";
  }
  if (attacker.duel !== target.duel) {
    return "ERR DUEL_MISMATCH";
  }
  const power = parser.parseIntStrict(args[2]);
  if (power === null) {
    return "ERR ARGS";
  }
  if (power < 1 || power > 20) {
    return "ERR RANGE";
  }
  if (attacker.stamina < power) {
    return "ERR STAMINA";
  }
  const bonus = st.STANCE_BONUS[attacker.stance];
  const dist = Math.max(Math.abs(attacker.x - target.x), Math.abs(attacker.y - target.y));
  let dmg = Math.floor(power * attacker.atk / 10) + bonus;
  if (dist <= 1) {
    dmg = dmg * 2;
  }
  history.record(hist, store);
  let applied = dmg;
  if (applied > target.hp) {
    applied = target.hp;
  }
  target.hp -= applied;
  attacker.stamina -= power;
  target.stamina += 1;
  if (target.stamina > st.MAX_STAMINA) {
    target.stamina = st.MAX_STAMINA;
  }
  store.strikes += 1;
  store.dmgSum += applied;
  return "OK STRIKE " + attacker.nid + " " + target.nid + " " + applied + " " + target.hp;
}

function resetDuel(store, hist) {
  history.record(hist, store);
  st.removeAll(store);
  return "OK RESET";
}

module.exports = { spawnDuelist, moveDuelist, strikeTarget, resetDuel };
