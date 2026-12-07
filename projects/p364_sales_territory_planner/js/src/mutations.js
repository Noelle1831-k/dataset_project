"use strict";

const { InputError, MAX_MONEY, parseInteger, requireArity, requireIdentifier } = require("./parser");
const { Entry } = require("./history");
const { MAX_TERRITORIES, Territory } = require("./store");

function lookup(store, ident) {
  const territory = store.get(ident);
  if (territory === undefined) {
    throw new InputError("NOT_FOUND");
  }
  return territory;
}

function add(store, history, args) {
  requireArity(args, 5);
  const ident = requireIdentifier(args[0]);
  const region = requireIdentifier(args[1]);
  const segment = requireIdentifier(args[2]);
  const product = requireIdentifier(args[3]);
  const quota = parseInteger(args[4], 0, MAX_MONEY);
  if (store.has(ident)) {
    throw new InputError("EXISTS");
  }
  if (store.size() >= MAX_TERRITORIES) {
    throw new InputError("ARG");
  }
  const territory = new Territory(ident, region, segment, product, quota);
  if (!store.insert(territory)) {
    throw new InputError("ARG");
  }
  history.push(new Entry("ADD", ident));
  return "OK ADD " + ident;
}

function assign(store, history, args) {
  requireArity(args, 2);
  const ident = requireIdentifier(args[0]);
  const rep = requireIdentifier(args[1]);
  const territory = lookup(store, ident);
  history.push(new Entry("ASSIGN", ident, null, territory.rep));
  territory.rep = rep;
  return "OK ASSIGN " + ident + " " + rep;
}

function update(store, history, args) {
  requireArity(args, 2);
  const ident = requireIdentifier(args[0]);
  const quota = parseInteger(args[1], 0, MAX_MONEY);
  const territory = lookup(store, ident);
  history.push(new Entry("UPDATE", ident, null, null, territory.quota));
  territory.quota = quota;
  return "OK UPDATE " + ident + " " + String(quota);
}

function record(store, history, args) {
  requireArity(args, 3);
  const ident = requireIdentifier(args[0]);
  const revenueDelta = parseInteger(args[1], 0, MAX_MONEY);
  const customerDelta = parseInteger(args[2], 0, MAX_MONEY);
  const territory = lookup(store, ident);
  if (territory.revenue + revenueDelta > MAX_MONEY) {
    throw new InputError("ARG");
  }
  if (territory.customers + customerDelta > MAX_MONEY) {
    throw new InputError("ARG");
  }
  history.push(new Entry("RECORD", ident, null, null, null,
    territory.revenue, territory.customers));
  territory.touch(revenueDelta, customerDelta);
  return "OK RECORD " + ident + " " + String(territory.revenue) + " " + String(territory.customers);
}

function remove(store, history, args) {
  requireArity(args, 1);
  const ident = requireIdentifier(args[0]);
  const territory = lookup(store, ident);
  const snapshot = territory.clone();
  store.erase(ident);
  history.push(new Entry("DELETE", ident, snapshot));
  return "OK DELETE " + ident;
}

function undo(store, history) {
  const entry = history.pop();
  if (entry === null) {
    throw new InputError("EMPTY_HISTORY");
  }
  if (entry.kind === "ADD") {
    store.erase(entry.id);
  } else if (entry.kind === "DELETE") {
    store.insert(entry.snapshot);
  } else if (entry.kind === "ASSIGN") {
    const territory = store.get(entry.id);
    if (territory !== undefined) {
      territory.rep = entry.oldRep;
    }
  } else if (entry.kind === "UPDATE") {
    const territory = store.get(entry.id);
    if (territory !== undefined) {
      territory.quota = entry.oldQuota;
    }
  } else if (entry.kind === "RECORD") {
    const territory = store.get(entry.id);
    if (territory !== undefined) {
      territory.revenue = entry.oldRevenue;
      territory.customers = entry.oldCustomers;
    }
  }
  return "OK UNDO " + entry.kind + " " + entry.id;
}

module.exports = { add, assign, update, record, remove, undo };
