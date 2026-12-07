// Aggregate statistics and fixed-format report emission.

const store = require("./store");

function meanHp(w) {
  let total = 0;
  let count = 0;
  for (const ent of w.entities) {
    if (!ent.active) {
      continue;
    }
    total += ent.hp;
    count += 1;
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function bestScore(w) {
  let best = null;
  for (const ent of w.entities) {
    if (!ent.active) {
      continue;
    }
    if (best === null) {
      best = ent;
      continue;
    }
    if (ent.score > best.score) {
      best = ent;
      continue;
    }
    if (ent.score === best.score && ent.eid < best.eid) {
      best = ent;
    }
  }
  return best;
}

function stats(w, hist) {
  const active = w.activeCount();
  const lines = [];
  lines.push(`STATS tick=${w.tick} entities=${w.entities.length} active=${active} projectiles=${w.shots.length}`);
  lines.push(`SCORE total=${w.score} kills=${w.kills} losses=${w.losses}`);
  lines.push(
    "KINDS " +
      `player=${w.kindCount("player")} ` +
      `alien=${w.kindCount("alien")} ` +
      `boss=${w.kindCount("boss")} ` +
      `powerup=${w.kindCount("powerup")}`
  );
  lines.push(`MEAN hp=${meanHp(w)}`);
  const champ = bestScore(w);
  if (champ === null) {
    lines.push("MAXSCORE id=- score=0");
  } else {
    lines.push(`MAXSCORE id=${champ.eid} score=${champ.score}`);
  }
  lines.push(`UNDO depth=${hist.depth()}`);
  return lines;
}

function state(w, hist) {
  if (!w.inited) {
    return ["ERR NOINIT"];
  }
  return [
    `STATE ${w.tick} ${w.entities.length} ${w.activeCount()} ${w.shots.length} ` +
      `${w.score} ${w.kills} ${w.losses} ${hist.depth()}`,
  ];
}

function capacity(w) {
  return store.MAX_ENTITIES - w.entities.length;
}

module.exports = { meanHp, bestScore, stats, state, capacity };
