"use strict";

const parser = require("./parser");
const store = require("./store");

function scoreOrder(cases) {
  return cases.slice().sort((left, right) => {
    const delta = store.scoreOf(right) - store.scoreOf(left);
    if (delta !== 0) {
      return delta;
    }
    if (left.duration !== right.duration) {
      return left.duration - right.duration;
    }
    if (left.cid < right.cid) {
      return -1;
    }
    if (left.cid > right.cid) {
      return 1;
    }
    return 0;
  });
}

function priorityOrder(cases) {
  return cases.slice().sort((left, right) => {
    if (right.priority !== left.priority) {
      return right.priority - left.priority;
    }
    if (left.duration !== right.duration) {
      return left.duration - right.duration;
    }
    if (left.cid < right.cid) {
      return -1;
    }
    if (left.cid > right.cid) {
      return 1;
    }
    return 0;
  });
}

function cmdRank(st, hist, toks) {
  if (toks.length !== 2) {
    return ["ERR ARG"];
  }
  const k = parser.parseUint(toks[1]);
  if (k === null) {
    return ["ERR ARG"];
  }
  if (k < 1 || k > 50) {
    return ["ERR RANGE"];
  }
  const rows = scoreOrder(Array.from(st.cases.values()));
  const picked = rows.slice(0, k);
  const out = ["RANK " + picked.length];
  let position = 1;
  for (const holder of picked) {
    out.push("R " + position + " " + holder.cid + " " + store.scoreOf(holder) + " " + holder.suite);
    position += 1;
  }
  return out;
}

function cmdSchedule(st, hist, toks) {
  if (toks.length !== 3) {
    return ["ERR ARG"];
  }
  const sid = toks[1];
  if (!parser.validId(sid)) {
    return ["ERR ARG"];
  }
  const capacity = parser.parseUint(toks[2]);
  if (capacity === null) {
    return ["ERR ARG"];
  }
  if (capacity > 1000000) {
    return ["ERR RANGE"];
  }
  if (!store.hasSuite(st, sid)) {
    return ["ERR NO_SUITE"];
  }
  const candidates = priorityOrder(store.casesFor(st, sid));
  let used = 0;
  let skipped = 0;
  const picked = [];
  for (const holder of candidates) {
    if (used + holder.duration <= capacity) {
      used += holder.duration;
      picked.push(holder);
    } else {
      skipped += 1;
    }
  }
  const out = ["SCHED " + sid + " " + picked.length + " " + used + " " + skipped];
  for (const holder of picked) {
    out.push("PICK " + holder.cid + " " + holder.priority + " " + holder.duration);
  }
  return out;
}

module.exports = { scoreOrder, priorityOrder, cmdRank, cmdSchedule };
