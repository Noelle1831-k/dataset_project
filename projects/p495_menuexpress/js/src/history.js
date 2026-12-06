"use strict";

const UNDO_DEPTH = 40;

function cloneState(st) {
  const rest = [];
  for (let i = 0; i < st.rest.length; i += 1) {
    const row = st.rest[i];
    rest.push({ id: row.id, name: row.name, eta: row.eta });
  }
  const dish = [];
  for (let i = 0; i < st.dish.length; i += 1) {
    const row = st.dish[i];
    dish.push({ id: row.id, rid: row.rid, name: row.name, price: row.price,
      prep: row.prep, cal: row.cal, tag: row.tag });
  }
  const menu = [];
  for (let i = 0; i < st.menu.length; i += 1) {
    const row = st.menu[i];
    const lines = [];
    for (let j = 0; j < row.lines.length; j += 1) {
      lines.push({ did: row.lines[j].did, qty: row.lines[j].qty });
    }
    let sched = null;
    if (row.sched !== null) {
      sched = {};
      const keys = Object.keys(row.sched);
      for (let k = 0; k < keys.length; k += 1) {
        sched[keys[k]] = row.sched[keys[k]];
      }
    }
    menu.push({ id: row.id, rid: row.rid, lines: lines, sched: sched });
  }
  return { rest: rest, dish: dish, menu: menu };
}

function push(st, hist) {
  while (hist.length >= UNDO_DEPTH) {
    hist.shift();
  }
  hist.push(cloneState(st));
}

function undo(st, hist) {
  if (hist.length === 0) {
    return -1;
  }
  const snap = hist.pop();
  st.rest = snap.rest;
  st.dish = snap.dish;
  st.menu = snap.menu;
  return hist.length;
}

function undoCommand(st, hist, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  const left = undo(st, hist);
  if (left < 0) {
    return "ERR NO_UNDO";
  }
  return "OK UNDO " + String(left);
}

module.exports = { UNDO_DEPTH, cloneState, push, undo, undoCommand };
