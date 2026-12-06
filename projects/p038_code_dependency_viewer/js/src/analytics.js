"use strict";

const query = require("./query");

function statsLine(st) {
  const m = st.count();
  const e = st.edges.length;
  let mods = 0;
  let classes = 0;
  let total = 0;
  let mx = 0;
  let isolated = 0;
  const ids = st.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const v = st.get(ids[i]);
    if (v.kind === "MOD") {
      mods += 1;
    } else {
      classes += 1;
    }
    total += v.lines;
    if (v.lines > mx) {
      mx = v.lines;
    }
    const deg = query.degrees(st, ids[i]);
    if (deg[0] === 0 && deg[1] === 0) {
      isolated += 1;
    }
  }
  let mean = 0;
  if (m > 0) {
    mean = Math.floor(total / m);
  }
  return "STATS modules=" + String(m) + " edges=" + String(e)
    + " mod=" + String(mods) + " class=" + String(classes)
    + " lines=" + String(total) + " mean=" + String(mean)
    + " max=" + String(mx) + " isolated=" + String(isolated);
}

function impactLine(st, mid) {
  const ids = query.impact(st, mid);
  let text = "IMPACT " + String(ids.length);
  for (let i = 0; i < ids.length; i += 1) {
    text += " " + ids[i];
  }
  return text;
}

function listLines(st, kind) {
  const rows = query.listMods(st, kind);
  const out = ["LIST " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    const m = rows[i];
    const deg = query.degrees(st, m.id);
    out.push(m.id + " " + m.name + " " + m.kind + " " + String(m.lines)
      + " " + String(deg[0]) + " " + String(deg[1]));
  }
  return out;
}

module.exports = { statsLine, impactLine, listLines };
