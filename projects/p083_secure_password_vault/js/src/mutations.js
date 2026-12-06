"use strict";

const analytics = require("./analytics");
const parser = require("./parser");
const storeModule = require("./store");

const POOLS = [
  "abcdefghijklmnopqrstuvwxyz",
  "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
  "0123456789",
  "!@#$%^&*()-_=+",
];
const FULL_POOL = POOLS.join("");

function nextSeed(seed) {
  return (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff;
}

function vaultNew(store, history, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const name = tokens[1];
  if (!parser.validVaultName(name)) {
    return ["ERR NAME"];
  }
  if (store.findVault(name) !== undefined) {
    return ["ERR EXISTS"];
  }
  if (store.vaults.size >= storeModule.MAX_VAULTS) {
    return ["ERR LIMIT"];
  }
  store.createVault(name);
  return ["OK VAULT " + name];
}

function addEntry(store, history, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARG"];
  }
  const vaultName = tokens[1];
  const site = tokens[2];
  const password = tokens[3];
  if (!parser.validVaultName(vaultName)) {
    return ["ERR NAME"];
  }
  const vault = store.findVault(vaultName);
  if (vault === undefined) {
    return ["ERR NOVAULT"];
  }
  if (!parser.validSite(site)) {
    return ["ERR SITE"];
  }
  if (password.length < parser.PASSWORD_MIN || password.length > parser.PASSWORD_MAX) {
    return ["ERR LEN"];
  }
  if (!parser.validPassword(password)) {
    return ["ERR CHAR"];
  }
  if (store.hasSite(vault, site)) {
    return ["ERR DUP"];
  }
  if (!store.roomInVault(vault) || store.totalEntries() >= storeModule.MAX_ENTRIES) {
    return ["ERR FULL"];
  }
  const score = analytics.scorePassword(password);
  const grade = analytics.gradeOf(score);
  const entry = store.insertEntry(vault, site, password, score, grade);
  history.push("ADD", entry.eid, null);
  return ["OK " + entry.eid + " " + score + " " + grade];
}

function editEntry(store, history, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const eid = parser.parseUint(tokens[1], 1, 999999999);
  if (eid === null) {
    return ["ERR ARG"];
  }
  const password = tokens[2];
  const entry = store.findEntry(eid);
  if (entry === undefined) {
    return ["ERR NOID"];
  }
  if (password.length < parser.PASSWORD_MIN || password.length > parser.PASSWORD_MAX) {
    return ["ERR LEN"];
  }
  if (!parser.validPassword(password)) {
    return ["ERR CHAR"];
  }
  const score = analytics.scorePassword(password);
  const grade = analytics.gradeOf(score);
  history.push("EDIT", entry.eid, entry.snapshot());
  entry.password = password;
  entry.score = score;
  entry.grade = grade;
  return ["OK " + entry.eid + " " + score + " " + grade];
}

function deleteEntry(store, history, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const eid = parser.parseUint(tokens[1], 1, 999999999);
  if (eid === null) {
    return ["ERR ARG"];
  }
  const entry = store.findEntry(eid);
  if (entry === undefined) {
    return ["ERR NOID"];
  }
  history.push("DEL", eid, entry.snapshot());
  store.dropEntry(eid);
  return ["OK " + eid];
}

function genPassword(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const length = parser.parseUint(tokens[1], 0, 100000);
  if (length === null) {
    return ["ERR ARG"];
  }
  if (length < 4 || length > 64) {
    return ["ERR LEN"];
  }
  const ids = parser.modeClasses(tokens[2]);
  if (ids === null) {
    return ["ERR MODE"];
  }
  const needed = ids.length;
  if (length < needed) {
    return ["ERR LEN"];
  }
  store.genSeq += 1;
  let seed = (store.genSeq * 2654435761 + 1013904223) & 0x7fffffff;
  const chars = [];
  for (let index = 0; index < length; index += 1) {
    seed = nextSeed(seed);
    chars.push(FULL_POOL[seed % FULL_POOL.length]);
  }
  const step = Math.floor(length / needed);
  for (let index = 0; index < needed; index += 1) {
    seed = nextSeed(seed);
    const pool = POOLS[ids[index]];
    chars[index * step] = pool[seed % pool.length];
  }
  return ["OK " + chars.join("")];
}

module.exports = {
  POOLS,
  FULL_POOL,
  vaultNew,
  addEntry,
  editEntry,
  deleteEntry,
  genPassword,
};
