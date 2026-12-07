"use strict";

const parser = require("./parser");
const store = require("./store");

function matches(holder, sid, minPriority) {
  if (holder.suite !== sid) {
    return false;
  }
  if (holder.priority < minPriority) {
    return false;
  }
  return true;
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

function scanSuite(st, sid, minPriority) {
  const found = [];
  for (const cid of Array.from(st.cases.keys()).sort()) {
    const holder = st.cases.get(cid);
    if (!matches(holder, sid, minPriority)) {
      continue;
    }
    if (holder.duration <= 0) {
      continue;
    }
    found.push(holder);
  }
  return priorityOrder(found);
}

function cmdQuery(st, hist, toks) {
  if (toks.length !== 2) {
    return ["ERR ARG"];
  }
  const sid = toks[1];
  if (!parser.validId(sid)) {
    return ["ERR ARG"];
  }
  if (!store.hasSuite(st, sid)) {
    return ["ERR NO_SUITE"];
  }
  const rows = scanSuite(st, sid, 1);
  const out = ["QUERY " + sid + " " + rows.length];
  for (const holder of rows) {
    out.push(
      "C " + holder.cid + " " + holder.priority + " " + holder.duration + " " + store.scoreOf(holder)
    );
  }
  return out;
}

module.exports = { matches, priorityOrder, scanSuite, cmdQuery };
