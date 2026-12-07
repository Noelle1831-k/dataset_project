"use strict";

const HISTORY_CAP = 200;

class Entry {
  constructor(action, row, emp, old_limit) {
    this.action = action;
    this.row = row || null;
    this.emp = emp || null;
    this.old_limit = old_limit || 0;
  }
}

class History {
  constructor() {
    this.entries = [];
    this.seq = 0;
  }

  push(entry) {
    if (this.entries.length >= HISTORY_CAP) {
      this.entries.shift();
    }
    this.entries.push(entry);
    this.seq += 1;
  }

  size() {
    return this.entries.length;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }
}

function restore_fields(row, snap) {
  row.days = snap.days;
  row.start = snap.start;
  row.kind = snap.kind;
  row.priority = snap.priority;
  row.status = snap.status;
}

function refund(store, emp, days) {
  const ledger = store.find_emp(emp);
  if (ledger === null) {
    return;
  }
  ledger.used -= days;
  if (ledger.used < 0) {
    ledger.used = 0;
  }
}

function apply_undo(store, hist) {
  const entry = hist.pop();
  if (entry === null) {
    return ["ERR EMPTY"];
  }
  const action = entry.action;
  let rid = entry.row !== null ? entry.row.id : 0;
  let row = null;
  if (action === "ADD") {
    store.remove_req(rid);
  } else if (action === "UPDATE") {
    row = store.find_req(rid);
    if (row !== null) {
      restore_fields(row, entry.row);
    }
  } else if (action === "DEL") {
    store.insert_req(entry.row.snapshot());
    if (entry.row.status === "APPROVED") {
      const ledger = store.ensure_emp(entry.row.emp);
      if (ledger !== null) {
        ledger.used += entry.row.days;
      }
    }
  } else if (action === "APPROVE") {
    row = store.find_req(rid);
    if (row !== null) {
      row.status = "PENDING";
      refund(store, row.emp, row.days);
    }
  } else if (action === "REJECT") {
    row = store.find_req(rid);
    if (row !== null) {
      row.status = "PENDING";
    }
  } else if (action === "LIMIT") {
    const ledger = store.find_emp(entry.emp);
    if (ledger !== null) {
      ledger.limit = entry.old_limit;
    }
    rid = 0;
  }
  return ["OK UNDO " + action + " " + rid];
}

function cmd_history(store, hist, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const lines = ["HISTORY " + hist.size()];
  for (let i = 0; i < hist.entries.length; i += 1) {
    const entry = hist.entries[i];
    const rid = entry.row !== null ? entry.row.id : 0;
    lines.push("H " + (i + 1) + " " + entry.action + " " + rid);
  }
  return lines;
}

module.exports = { HISTORY_CAP, Entry, History, restore_fields, refund, apply_undo, cmd_history };
