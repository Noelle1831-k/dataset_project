"use strict";

const parser = require("./parser");
const storeLib = require("./store");
const history = require("./history");

function read_fields(tokens, pos) {
  const days = parser.parse_int(tokens[pos], 1, 60);
  const start = parser.parse_int(tokens[pos + 1], 1, 365);
  const kind = parser.parse_kind(tokens[pos + 2]);
  const prio = parser.parse_int(tokens[pos + 3], 1, 9);
  if (days === null || start === null || kind === null || prio === null) {
    return null;
  }
  if (start + days - 1 > 365) {
    return null;
  }
  return { days: days, start: start, kind: kind, priority: prio };
}

function overlaps(store, emp, start, days, skip_id) {
  const end = start + days - 1;
  for (let i = 0; i < store.requests.length; i += 1) {
    const row = store.requests[i];
    if (row.emp !== emp || row.status !== "APPROVED") {
      continue;
    }
    if (row.id === skip_id) {
      continue;
    }
    if (start <= row.end_day() && row.start <= end) {
      return true;
    }
  }
  return false;
}

function cmd_add(store, hist, tokens) {
  if (tokens.length !== 6) {
    return ["ERR SYNTAX"];
  }
  const emp = tokens[1];
  if (!parser.valid_emp(emp)) {
    return ["ERR ARG"];
  }
  const fields = read_fields(tokens, 2);
  if (fields === null) {
    return ["ERR ARG"];
  }
  const ledger = store.ensure_emp(emp);
  if (ledger === null || store.next_id > 999999) {
    return ["ERR LIMIT"];
  }
  const row = new storeLib.Request(store.next_id, emp, fields.days, fields.start,
    fields.kind, fields.priority);
  if (!store.insert_req(row)) {
    return ["ERR LIMIT"];
  }
  store.next_id += 1;
  hist.push(new history.Entry("ADD", row.snapshot(), null, 0));
  return ["OK ADD " + row.id + " PENDING"];
}

function cmd_update(store, hist, tokens) {
  if (tokens.length !== 6) {
    return ["ERR SYNTAX"];
  }
  const rid = parser.parse_int(tokens[1], 1, 999999);
  if (rid === null) {
    return ["ERR ARG"];
  }
  const fields = read_fields(tokens, 2);
  if (fields === null) {
    return ["ERR ARG"];
  }
  const row = store.find_req(rid);
  if (row === null) {
    return ["ERR NOTFOUND"];
  }
  if (row.status !== "PENDING") {
    return ["ERR STATE"];
  }
  hist.push(new history.Entry("UPDATE", row.snapshot(), null, 0));
  row.days = fields.days;
  row.start = fields.start;
  row.kind = fields.kind;
  row.priority = fields.priority;
  return ["OK UPDATE " + rid];
}

function cmd_del(store, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const rid = parser.parse_int(tokens[1], 1, 999999);
  if (rid === null) {
    return ["ERR ARG"];
  }
  const row = store.find_req(rid);
  if (row === null) {
    return ["ERR NOTFOUND"];
  }
  hist.push(new history.Entry("DEL", row.snapshot(), null, 0));
  if (row.status === "APPROVED") {
    const ledger = store.find_emp(row.emp);
    if (ledger !== null) {
      ledger.used -= row.days;
      if (ledger.used < 0) {
        ledger.used = 0;
      }
    }
  }
  store.remove_req(rid);
  return ["OK DEL " + rid];
}

function cmd_approve(store, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const rid = parser.parse_int(tokens[1], 1, 999999);
  if (rid === null) {
    return ["ERR ARG"];
  }
  const row = store.find_req(rid);
  if (row === null) {
    return ["ERR NOTFOUND"];
  }
  if (row.status !== "PENDING") {
    return ["ERR STATE"];
  }
  const ledger = store.ensure_emp(row.emp);
  if (ledger === null) {
    return ["ERR LIMIT"];
  }
  if (ledger.used + row.days > ledger.limit) {
    return ["ERR BALANCE"];
  }
  if (overlaps(store, row.emp, row.start, row.days, row.id)) {
    return ["ERR OVERLAP"];
  }
  hist.push(new history.Entry("APPROVE", row.snapshot(), null, 0));
  row.status = "APPROVED";
  ledger.used += row.days;
  return ["OK APPROVE " + rid + " " + ledger.used];
}

function cmd_reject(store, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const rid = parser.parse_int(tokens[1], 1, 999999);
  if (rid === null) {
    return ["ERR ARG"];
  }
  const row = store.find_req(rid);
  if (row === null) {
    return ["ERR NOTFOUND"];
  }
  if (row.status !== "PENDING") {
    return ["ERR STATE"];
  }
  hist.push(new history.Entry("REJECT", row.snapshot(), null, 0));
  row.status = "REJECTED";
  return ["OK REJECT " + rid];
}

function cmd_setlimit(store, hist, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const emp = tokens[1];
  const limit = parser.parse_int(tokens[2], 1, 60);
  if (!parser.valid_emp(emp) || limit === null) {
    return ["ERR ARG"];
  }
  const ledger = store.ensure_emp(emp);
  if (ledger === null) {
    return ["ERR LIMIT"];
  }
  hist.push(new history.Entry("LIMIT", null, emp, ledger.limit));
  ledger.limit = limit;
  return ["OK LIMIT " + emp + " " + limit];
}

module.exports = { read_fields, overlaps, cmd_add, cmd_update, cmd_del, cmd_approve, cmd_reject, cmd_setlimit };
