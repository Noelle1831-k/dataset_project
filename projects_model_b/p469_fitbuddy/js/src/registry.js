"use strict";

const { EXERCISES } = require("./domain");
const { InputError } = require("./lexer");

function createRegistry() {
  const users = new Map();

  function add(user) {
    if (users.has(user.uid)) {
      throw new InputError("EXISTS", user.uid);
    }
    users.set(user.uid, user);
  }

  function put(user) {
    users.set(user.uid, user);
  }

  function get(uid) {
    if (!users.has(uid)) {
      throw new InputError("NOT_FOUND", uid);
    }
    return users.get(uid);
  }

  function has(uid) {
    return users.has(uid);
  }

  function remove(uid) {
    if (!users.has(uid)) {
      return false;
    }
    users.delete(uid);
    return true;
  }

  function count() {
    return users.size;
  }

  function orderedUids() {
    const ids = Array.from(users.keys());
    ids.sort();
    return ids;
  }

  function catalogCount() {
    return EXERCISES.length;
  }

  return { users, add, put, get, has, remove, count, orderedUids, catalogCount };
}

module.exports = { createRegistry };
