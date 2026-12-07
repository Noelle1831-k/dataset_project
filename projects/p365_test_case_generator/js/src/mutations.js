"use strict";

const { parse_int, parse_kind, parse_vector, parse_range, valid_name } = require("./parser");
const { MAX_CASES, MAX_WEIGHT, MAX_ARITY, Case, Suite, expect_of } = require("./store");

const MAX_GEN = 12;

function op_suite(store, tok) {
  if (tok.length !== 4) {
    return "ERR ARG";
  }
  const name = tok[0];
  if (!valid_name(name)) {
    return "ERR ARG";
  }
  const arity = parse_int(tok[1]);
  if (arity === null || arity < 1 || arity > MAX_ARITY) {
    return "ERR ARG";
  }
  const rng = parse_range(tok[2], tok[3]);
  if (rng === null) {
    return "ERR ARG";
  }
  if (store.find(name) !== null) {
    return "ERR DUP";
  }
  const suite = new Suite(name, arity, rng[0], rng[1]);
  if (!store.put(suite)) {
    return "ERR CAP";
  }
  return "OK SUITE " + name + " " + String(arity) + " " + String(rng[0]) + " " + String(rng[1]);
}

function read_weight(tok) {
  const w = parse_int(tok);
  if (w === null || w < 1 || w > MAX_WEIGHT) {
    return -1;
  }
  return w;
}

function op_add(store, tok) {
  if (tok.length < 3) {
    return "ERR ARG";
  }
  const suite = store.find(tok[0]);
  if (suite === null) {
    return "ERR SUITE";
  }
  const kind = parse_kind(tok[1]);
  if (kind < 0) {
    return "ERR KIND";
  }
  const weight = read_weight(tok[2]);
  if (weight < 0) {
    return "ERR WEIGHT";
  }
  const args = parse_vector(tok.slice(3), suite.arity);
  if (args === null) {
    return "ERR ARG";
  }
  if (suite.cases.length >= MAX_CASES) {
    return "ERR CAP";
  }
  const cid = suite.new_cid();
  suite.cases.push(new Case(cid, kind, weight, args));
  suite.next_id += 1;
  return "OK ADD " + cid;
}

function op_upd(store, tok) {
  if (tok.length < 3) {
    return "ERR ARG";
  }
  const suite = store.find(tok[0]);
  if (suite === null) {
    return "ERR SUITE";
  }
  const c = suite.find(tok[1]);
  if (c === null) {
    return "ERR ID";
  }
  const kind = parse_kind(tok[2]);
  if (kind < 0) {
    return "ERR KIND";
  }
  if (tok.length < 4) {
    return "ERR ARG";
  }
  const weight = read_weight(tok[3]);
  if (weight < 0) {
    return "ERR WEIGHT";
  }
  const args = parse_vector(tok.slice(4), suite.arity);
  if (args === null) {
    return "ERR ARG";
  }
  c.kind = kind;
  c.weight = weight;
  c.args = args;
  c.expected = expect_of(args);
  return "OK UPD " + c.cid;
}

function op_del(store, tok) {
  if (tok.length !== 2) {
    return "ERR ARG";
  }
  const suite = store.find(tok[0]);
  if (suite === null) {
    return "ERR SUITE";
  }
  const cid = tok[1];
  let idx = -1;
  for (let i = 0; i < suite.cases.length; i += 1) {
    if (suite.cases[i].cid === cid) {
      idx = i;
      break;
    }
  }
  if (idx < 0) {
    return "ERR ID";
  }
  suite.cases.splice(idx, 1);
  return "OK DEL " + cid;
}

function gen_point(suite, i, j) {
  const lo = suite.lo;
  const hi = suite.hi;
  const mid = Math.floor((lo + hi) / 2);
  const up = Math.floor((lo + hi + 1) / 2);
  const spread = hi - lo;
  let step = Math.floor(spread / 7);
  if (step < 1) {
    step = 1;
  }
  const base = [lo, hi, 0, mid, up, lo + step, hi - step, -step];
  let v = base[(i * 3 + j * 5 + spread) % 8];
  v += (i % 3) - 1;
  if (v < lo) {
    v = lo;
  }
  if (v > hi) {
    v = hi;
  }
  return v;
}

function op_gen(store, tok) {
  if (tok.length !== 3) {
    return "ERR ARG";
  }
  const suite = store.find(tok[0]);
  if (suite === null) {
    return "ERR SUITE";
  }
  const kind = parse_kind(tok[1]);
  if (kind < 0) {
    return "ERR KIND";
  }
  const count = parse_int(tok[2]);
  if (count === null || count < 1 || count > MAX_GEN) {
    return "ERR ARG";
  }
  if (suite.cases.length + count > MAX_CASES) {
    return "ERR CAP";
  }
  for (let i = 0; i < count; i += 1) {
    const args = [];
    for (let j = 0; j < suite.arity; j += 1) {
      args.push(gen_point(suite, i, j));
    }
    const weight = 1000 + ((i * 375) % 4000);
    const cid = suite.new_cid();
    suite.cases.push(new Case(cid, kind, weight, args));
    suite.next_id += 1;
  }
  return "OK GEN " + String(count);
}

module.exports = { op_suite, op_add, op_upd, op_del, op_gen, gen_point, read_weight };
