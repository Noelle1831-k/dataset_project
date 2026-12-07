"use strict";

const { fail } = require("./lexer");
const { KINDS } = require("./domain");

const CAPACITY = 128;

function compareId(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function createRegistry() {
  let items = new Map();

  function has(ident) {
    return items.has(ident);
  }

  function get(ident) {
    const object = items.get(ident);
    if (object === undefined) fail("NOT_FOUND");
    return object;
  }

  function add(object) {
    if (items.has(object.id)) fail("EXISTS");
    if (items.size >= CAPACITY) fail("CAPACITY");
    items.set(object.id, object);
  }

  function replace(object) {
    if (!items.has(object.id)) fail("NOT_FOUND");
    items.set(object.id, object);
  }

  function remove(ident) {
    get(ident);
    items.delete(ident);
  }

  function list() {
    return Array.from(items.values()).sort(compareId);
  }

  function snapshot() {
    return new Map(items);
  }

  function restore(state) {
    items = new Map(state);
  }

  function count() {
    return items.size;
  }

  function kindCounts() {
    const totals = {};
    for (const kind of KINDS) totals[kind] = 0;
    for (const object of items.values()) totals[object.kind] += 1;
    return totals;
  }

  return { has, get, add, replace, remove, list, snapshot, restore, count, kindCounts };
}

module.exports = { CAPACITY, compareId, createRegistry };
