// Create / move / shoot / step transitions and kill resolution.

const parser = require("./parser");
const store = require("./store");

function addEntity(w, tokens) {
  if (tokens.length !== 7) {
    return "ERR ARGS";
  }
  const eid = tokens[1];
  if (!parser.validId(eid)) {
    return "ERR SYNTAX";
  }
  if (!parser.validKind(tokens[2])) {
    return "ERR ARGS";
  }
  if (w.find(eid) !== null) {
    return "ERR DUP";
  }
  const x = parser.parseIntArg(tokens, 3, 0, 98);
  const y = parser.parseIntArg(tokens, 4, 0, 98);
  const hp = parser.parseIntArg(tokens, 5, 0, 1000000);
  const score = parser.parseIntArg(tokens, 6, 0, 1000000);
  if (!x.ok) {
    return "ERR RANGE";
  }
  if (!y.ok) {
    return "ERR RANGE";
  }
  if (!hp.ok || !score.ok) {
    return "ERR RANGE";
  }
  if (w.entities.length >= store.MAX_ENTITIES) {
    return "ERR LIMIT";
  }
  w.entities.push(new store.Entity(eid, tokens[2], x.value, y.value, hp.value, score.value));
  return `OK ADD ${eid}`;
}

function moveEntity(w, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARGS";
  }
  const eid = tokens[1];
  if (!parser.validId(eid)) {
    return "ERR SYNTAX";
  }
  const dx = parser.parseIntArg(tokens, 2, -50, 50);
  const dy = parser.parseIntArg(tokens, 3, -50, 50);
  if (!dx.ok || !dy.ok) {
    return "ERR RANGE";
  }
  const ent = w.find(eid);
  if (ent === null) {
    return "ERR NOTFOUND";
  }
  if (!ent.active) {
    return "ERR INACTIVE";
  }
  ent.x = w.clamp(ent.x + dx.value);
  ent.y = w.clampY(ent.y + dy.value);
  return `OK MOVE ${eid} ${ent.x} ${ent.y}`;
}

function shoot(w, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARGS";
  }
  const eid = tokens[1];
  if (!parser.validId(eid)) {
    return "ERR SYNTAX";
  }
  const power = parser.parseIntArg(tokens, 2, 1, 1000);
  const dy = parser.parseIntArg(tokens, 3, -10, 10);
  if (!power.ok || !dy.ok) {
    return "ERR RANGE";
  }
  if (dy.value === 0) {
    return "ERR ARGS";
  }
  const ent = w.find(eid);
  if (ent === null) {
    return "ERR NOTFOUND";
  }
  if (!ent.active) {
    return "ERR INACTIVE";
  }
  if (w.shots.length >= store.MAX_PROJECTILES) {
    return "ERR LIMIT";
  }
  const pid = w.nextPid;
  w.nextPid = pid + 1;
  w.shots.push(new store.Shot(pid, eid, ent.x, ent.y, dy.value, power.value));
  return `OK SHOOT ${pid}`;
}

function pickTarget(w, shot) {
  let best = null;
  for (const ent of w.entities) {
    if (!ent.active || ent.kind === "player") {
      continue;
    }
    if (ent.x !== shot.x || ent.y !== shot.y) {
      continue;
    }
    if (best === null || ent.eid < best.eid) {
      best = ent;
    }
  }
  return best;
}

function resolveStep(w) {
  const survivors = [];
  for (const shot of w.shots) {
    shot.y = shot.y + shot.dy;
    if (shot.y < 0 || shot.y >= w.height) {
      continue;
    }
    const target = pickTarget(w, shot);
    if (target === null) {
      survivors.push(shot);
      continue;
    }
    target.hp = target.hp - shot.power;
    if (target.hp <= 0) {
      target.hp = 0;
      target.active = 0;
      w.score = w.score + target.score;
      w.kills = w.kills + 1;
    }
  }
  w.shots = survivors;
  for (const ent of w.entities) {
    if (!ent.active) {
      continue;
    }
    if (ent.kind !== "alien") {
      continue;
    }
    if (ent.y >= w.height - 1) {
      ent.active = 0;
      w.losses = w.losses + 1;
    }
  }
  return w;
}

function step(w, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const n = parser.parseIntArg(tokens, 1, 1, 50);
  if (!n.ok) {
    return "ERR RANGE";
  }
  let i = 0;
  while (i < n.value) {
    w.tick = w.tick + 1;
    resolveStep(w);
    i += 1;
  }
  return `OK STEP ${w.tick}`;
}

module.exports = { addEntity, moveEntity, shoot, pickTarget, resolveStep, step };
