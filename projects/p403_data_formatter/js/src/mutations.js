"use strict";

const parser = require("./parser");

function readFields(args) {
  if (args.length !== 5) {
    return { error: "ERR ARGS", record: null };
  }
  const id = parser.parseId(args[0]);
  const name = args[1];
  const score = parser.parseScore(args[2]);
  const city = args[3];
  const active = parser.parseActive(args[4]);
  if (id === null || score === null || active === null) {
    return { error: "ERR VALUE", record: null };
  }
  if (!parser.isWord(name) || !parser.isWord(city)) {
    return { error: "ERR VALUE", record: null };
  }
  return { error: null, record: { id, name, score, city, active } };
}

function addRecord(store, history, args) {
  const parsed = readFields(args);
  if (parsed.error) {
    return parsed.error;
  }
  if (store.get(parsed.record.id) !== undefined) {
    return "ERR DUP";
  }
  history.record(store);
  store.add(parsed.record);
  return "OK ADD " + parsed.record.id;
}

function updateRecord(store, history, args) {
  const parsed = readFields(args);
  if (parsed.error) {
    return parsed.error;
  }
  if (store.get(parsed.record.id) === undefined) {
    return "ERR NOTFOUND";
  }
  history.record(store);
  store.add(parsed.record);
  return "OK UPDATE " + parsed.record.id;
}

function deleteRecord(store, history, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const id = parser.parseId(args[0]);
  if (id === null) {
    return "ERR VALUE";
  }
  if (store.get(id) === undefined) {
    return "ERR NOTFOUND";
  }
  history.record(store);
  store.remove(id);
  return "OK DELETE " + id;
}

function upperWord(text) {
  let out = "";
  for (const ch of text) {
    if (ch >= "a" && ch <= "z") {
      out += String.fromCharCode(ch.charCodeAt(0) - 32);
    } else {
      out += ch;
    }
  }
  return out;
}

function formatData(store, history, args) {
  if (args.length < 1) {
    return "ERR ARGS";
  }
  const rule = args[0];
  if (rule === "DEDUP") {
    if (args.length !== 2 || (args[1] !== "name" && args[1] !== "city")) {
      return "ERR VALUE";
    }
    const key = args[1];
    history.record(store);
    const seen = new Set();
    let removed = 0;
    for (const id of store.ids()) {
      const value = store.get(id)[key];
      if (seen.has(value)) {
        store.remove(id);
        removed += 1;
      } else {
        seen.add(value);
      }
    }
    return "OK FORMAT " + removed;
  }
  if (rule === "SCALE") {
    if (args.length !== 3 || args[1] !== "score") {
      return "ERR VALUE";
    }
    const pct = parser.parsePct(args[2]);
    if (pct === null) {
      return "ERR VALUE";
    }
    history.record(store);
    let changed = 0;
    for (const id of store.ids()) {
      const record = store.get(id);
      let value = Math.floor((record.score * pct) / 100);
      if (value > 1000) {
        value = 1000;
      }
      if (value !== record.score) {
        record.score = value;
        changed += 1;
      }
    }
    return "OK FORMAT " + changed;
  }
  if (rule === "UPPER") {
    if (args.length !== 2 || (args[1] !== "name" && args[1] !== "city")) {
      return "ERR VALUE";
    }
    const key = args[1];
    history.record(store);
    let changed = 0;
    for (const id of store.ids()) {
      const record = store.get(id);
      const value = upperWord(record[key]);
      if (value !== record[key]) {
        record[key] = value;
        changed += 1;
      }
    }
    return "OK FORMAT " + changed;
  }
  return "ERR VALUE";
}

module.exports = { readFields, addRecord, updateRecord, deleteRecord, upperWord, formatData };
