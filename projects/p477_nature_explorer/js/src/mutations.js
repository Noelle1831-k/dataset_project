"use strict";

const {
  isField, isHabitat, isKind, parseId, parseInteger, validName
} = require("./parser");

function fail(code) {
  console.log("ERR " + code);
}

function cmdAdd(store, history, args) {
  if (args.length !== 5) {
    fail("ARG");
    return;
  }
  const kind = args[0];
  const habitat = args[1];
  const rarity = parseInteger(args[2]);
  const count = parseInteger(args[3]);
  const name = args[4];
  if (rarity === null || count === null || !validName(name)) {
    fail("ARG");
    return;
  }
  if (!isKind(kind) || !isHabitat(habitat)) {
    fail("DOMAIN");
    return;
  }
  if (rarity < 1 || rarity > 100 || count < 1 || count > 999) {
    fail("DOMAIN");
    return;
  }
  const entity = store.add(kind, habitat, rarity, count, name);
  if (entity === null) {
    fail("LIMIT");
    return;
  }
  history.recordAdd(entity.id);
  console.log("OK " + entity.id);
}

function cmdUpdate(store, history, args) {
  if (args.length !== 3) {
    fail("ARG");
    return;
  }
  const ident = parseId(args[0]);
  if (ident === null) {
    fail("ARG");
    return;
  }
  const index = store.findIndex(ident);
  if (index < 0) {
    fail("MISSING");
    return;
  }
  const field = args[1];
  const value = args[2];
  if (!isField(field)) {
    fail("DOMAIN");
    return;
  }
  const before = store.items[index].clone();
  const updated = before.clone();
  if (field === "kind") {
    if (!isKind(value)) {
      fail("DOMAIN");
      return;
    }
    updated.kind = value;
  } else if (field === "habitat") {
    if (!isHabitat(value)) {
      fail("DOMAIN");
      return;
    }
    updated.habitat = value;
  } else if (field === "rarity") {
    const number = parseInteger(value);
    if (number === null) {
      fail("ARG");
      return;
    }
    if (number < 1 || number > 100) {
      fail("DOMAIN");
      return;
    }
    updated.rarity = number;
  } else if (field === "count") {
    const number = parseInteger(value);
    if (number === null) {
      fail("ARG");
      return;
    }
    if (number < 1 || number > 999) {
      fail("DOMAIN");
      return;
    }
    updated.count = number;
  } else {
    if (!validName(value)) {
      fail("ARG");
      return;
    }
    updated.name = value;
  }
  history.recordUpdate(index, before);
  store.replace(index, updated);
  console.log("OK " + ident);
}

function cmdDelete(store, history, args) {
  if (args.length !== 1) {
    fail("ARG");
    return;
  }
  const ident = parseId(args[0]);
  if (ident === null) {
    fail("ARG");
    return;
  }
  const index = store.findIndex(ident);
  if (index < 0) {
    fail("MISSING");
    return;
  }
  const removed = store.removeIndex(index);
  history.recordDelete(index, removed);
  console.log("OK " + ident);
}

module.exports = { cmdAdd, cmdUpdate, cmdDelete };
