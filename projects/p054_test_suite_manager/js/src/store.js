"use strict";

const MAX_CASES = 300;
const MAX_SUITES = 50;
const DURATION_MAX = 100000;

function makeCase(cid, suite, priority, duration) {
  return { cid, suite, priority, duration };
}

function cloneCase(holder) {
  return makeCase(holder.cid, holder.suite, holder.priority, holder.duration);
}

function scoreOf(holder) {
  return holder.priority * 20000 + (DURATION_MAX - holder.duration);
}

function makeStore() {
  return {
    suites: new Map(),
    cases: new Map(),
    suiteOrder: [],
  };
}

function caseCount(st) {
  return st.cases.size;
}

function suiteCount(st) {
  return st.suites.size;
}

function hasSuite(st, sid) {
  return st.suites.has(sid);
}

function addSuite(st, sid, budget) {
  if (st.suites.has(sid)) {
    return "DUP";
  }
  if (st.suites.size >= MAX_SUITES) {
    return "LIMIT";
  }
  st.suites.set(sid, budget);
  st.suiteOrder.push(sid);
  return null;
}

function addCase(st, holder) {
  if (st.cases.has(holder.cid)) {
    return "DUP";
  }
  if (st.cases.size >= MAX_CASES) {
    return "LIMIT";
  }
  st.cases.set(holder.cid, holder);
  return null;
}

function suiteBudget(st, sid) {
  const budget = st.suites.get(sid);
  return budget === undefined ? null : budget;
}

function sortedIds(st) {
  return Array.from(st.cases.keys()).sort();
}

function casesFor(st, sid) {
  const picked = [];
  for (const cid of sortedIds(st)) {
    const holder = st.cases.get(cid);
    if (holder.suite === sid) {
      picked.push(holder);
    }
  }
  return picked;
}

function foldDurations(st, sid) {
  let total = 0;
  for (const holder of st.cases.values()) {
    if (holder.suite === sid) {
      total += holder.duration;
    }
  }
  return total;
}

function dropSuite(st, sid) {
  const victims = casesFor(st, sid).map((holder) => holder.cid);
  for (const cid of victims) {
    st.cases.delete(cid);
  }
  if (st.suites.has(sid)) {
    st.suites.delete(sid);
    const at = st.suiteOrder.indexOf(sid);
    if (at >= 0) {
      st.suiteOrder.splice(at, 1);
    }
  }
  return victims;
}

module.exports = {
  MAX_CASES,
  MAX_SUITES,
  DURATION_MAX,
  makeCase,
  cloneCase,
  scoreOf,
  makeStore,
  caseCount,
  suiteCount,
  hasSuite,
  addSuite,
  addCase,
  suiteBudget,
  casesFor,
  foldDurations,
  dropSuite,
};
