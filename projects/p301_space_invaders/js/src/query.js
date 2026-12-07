// Filtering, range scans and predicate matching over the fleet.

const parser = require("./parser");

function queryEntity(w, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const eid = tokens[1];
  if (!parser.validId(eid)) {
    return ["ERR SYNTAX"];
  }
  const ent = w.find(eid);
  if (ent === null) {
    return ["ERR NOTFOUND"];
  }
  const active = ent.active ? 1 : 0;
  return [`ENTITY ${ent.eid} ${ent.kind} ${ent.x} ${ent.y} ${ent.hp} ${ent.score} ${active}`];
}

function sortIds(rows) {
  const out = rows.slice();
  for (let i = 1; i < out.length; i += 1) {
    const key = out[i];
    let j = i - 1;
    while (j >= 0 && out[j].eid > key.eid) {
      out[j + 1] = out[j];
      j -= 1;
    }
    out[j + 1] = key;
  }
  return out;
}

function queryKind(w, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const kind = tokens[2];
  if (!parser.validKind(kind)) {
    return ["ERR ARGS"];
  }
  const rows = [];
  for (const ent of w.entities) {
    if (ent.active && ent.kind === kind) {
      rows.push(ent);
    }
  }
  const sorted = sortIds(rows);
  if (sorted.length === 0) {
    return [`LIST ${kind} 0`];
  }
  const lines = [`LIST ${kind} ${sorted.length}`];
  for (const ent of sorted) {
    lines.push(`ROW ${ent.eid} ${ent.x} ${ent.y} ${ent.hp} ${ent.score}`);
  }
  return lines;
}

function inBox(ent, x0, y0, x1, y1) {
  if (ent.x < x0 || ent.x > x1) {
    return false;
  }
  if (ent.y < y0 || ent.y > y1) {
    return false;
  }
  return true;
}

function queryRange(w, tokens) {
  if (tokens.length !== 6) {
    return ["ERR ARGS"];
  }
  const x0 = parser.parseIntArg(tokens, 2, 0, 98);
  const y0 = parser.parseIntArg(tokens, 3, 0, 98);
  const x1 = parser.parseIntArg(tokens, 4, 0, 98);
  const y1 = parser.parseIntArg(tokens, 5, 0, 98);
  if (!x0.ok || !y0.ok || !x1.ok || !y1.ok) {
    return ["ERR RANGE"];
  }
  if (x0.value > x1.value || y0.value > y1.value) {
    return ["ERR ARGS"];
  }
  const rows = [];
  for (const ent of w.entities) {
    if (!ent.active) {
      continue;
    }
    if (inBox(ent, x0.value, y0.value, x1.value, y1.value)) {
      rows.push(ent);
    }
  }
  const sorted = sortIds(rows);
  const lines = [`BOX ${x0.value} ${y0.value} ${x1.value} ${y1.value} ${sorted.length}`];
  for (const ent of sorted) {
    lines.push(`ROW ${ent.eid} ${ent.kind} ${ent.x} ${ent.y} ${ent.hp}`);
  }
  return lines;
}

function dispatchQuery(w, tokens) {
  if (tokens.length < 2) {
    return ["ERR ARGS"];
  }
  const sub = tokens[1];
  if (sub === "kind") {
    return queryKind(w, tokens);
  }
  if (sub === "range") {
    return queryRange(w, tokens);
  }
  if (sub === "all") {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    const rows = sortIds(w.entities.filter((ent) => ent.active));
    const lines = [`ALL ${rows.length}`];
    for (const ent of rows) {
      lines.push(`ROW ${ent.eid} ${ent.kind} ${ent.hp} ${ent.score}`);
    }
    return lines;
  }
  return queryEntity(w, tokens);
}

module.exports = { queryEntity, sortIds, queryKind, inBox, queryRange, dispatchQuery };
