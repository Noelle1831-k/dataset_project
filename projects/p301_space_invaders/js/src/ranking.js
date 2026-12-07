// Deterministic multi-key ranking with explicit tie-breaking.

const parser = require("./parser");

function better(a, b) {
  if (a.score !== b.score) {
    return a.score > b.score;
  }
  if (a.hp !== b.hp) {
    return a.hp > b.hp;
  }
  return a.eid < b.eid;
}

function selectionSort(rows) {
  const out = rows.slice();
  let i = 0;
  while (i < out.length - 1) {
    let best = i;
    let j = i + 1;
    while (j < out.length) {
      if (better(out[j], out[best])) {
        best = j;
      }
      j += 1;
    }
    if (best !== i) {
      const tmp = out[i];
      out[i] = out[best];
      out[best] = tmp;
    }
    i += 1;
  }
  return out;
}

function rank(w, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const k = parser.parseIntArg(tokens, 1, 1, 100);
  if (!k.ok) {
    return ["ERR RANGE"];
  }
  const rows = [];
  for (const ent of w.entities) {
    if (!ent.active || ent.kind === "player") {
      continue;
    }
    rows.push(ent);
  }
  const sorted = selectionSort(rows);
  const take = Math.min(k.value, sorted.length);
  const lines = [`RANK ${take}`];
  let pos = 1;
  for (const ent of sorted) {
    if (pos > take) {
      break;
    }
    lines.push(`TOP ${pos} ${ent.eid} ${ent.score} ${ent.hp} ${ent.y}`);
    pos += 1;
  }
  return lines;
}

function topOne(w) {
  let best = null;
  for (const ent of w.entities) {
    if (!ent.active) {
      continue;
    }
    if (best === null || better(ent, best)) {
      best = ent;
    }
  }
  return best;
}

module.exports = { better, selectionSort, rank, topOne };
