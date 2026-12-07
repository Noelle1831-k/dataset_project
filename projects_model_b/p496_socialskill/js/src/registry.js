"use strict";

const { ProtocolError } = require("./lexer");
const domain = require("./domain");

function createRegistry() {
  const users = new Map();
  let mutations = 0;

  function has(uid) {
    return users.has(uid);
  }

  function get(uid) {
    if (!users.has(uid)) throw new ProtocolError("NOUSER");
    return users.get(uid);
  }

  function add(user) {
    users.set(user.uid, user);
    mutations += 1;
  }

  function allUsers() {
    return Array.from(users.keys())
      .sort((left, right) => (left < right ? -1 : left > right ? 1 : 0))
      .map((key) => users.get(key));
  }

  function count() {
    return users.size;
  }

  function totalPoints() {
    let total = 0;
    for (const user of users.values()) total += domain.totalPoints(user);
    return total;
  }

  function snapshot() {
    const saved = new Map();
    for (const [uid, user] of users.entries()) saved.set(uid, domain.cloneUser(user));
    return saved;
  }

  function restore(saved) {
    users.clear();
    for (const [uid, user] of saved.entries()) users.set(uid, domain.cloneUser(user));
    mutations += 1;
  }

  return { has, get, add, allUsers, count, totalPoints, snapshot, restore };
}

module.exports = { createRegistry };
