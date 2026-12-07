"use strict";

const { cloneUser, ERR, MAX_USERS } = require("./domain");

function createRegistry() {
  const users = {};

  function count() {
    return Object.keys(users).length;
  }

  function totalRecords() {
    return allUsers().reduce((total, user) => total + user.records.length, 0);
  }

  function has(uid) {
    return Object.prototype.hasOwnProperty.call(users, uid);
  }

  function get(uid) {
    return has(uid) ? users[uid] : undefined;
  }

  function add(user) {
    if (has(user.uid)) {
      return ERR.exists;
    }
    if (count() >= MAX_USERS) {
      return ERR.full;
    }
    users[user.uid] = user;
    return null;
  }

  function remove(uid) {
    if (!has(uid)) {
      return ERR.notFound;
    }
    delete users[uid];
    return null;
  }

  function allUsers() {
    return Object.keys(users).sort().map((uid) => users[uid]);
  }

  function cloneUsers() {
    const detached = {};
    for (const uid of Object.keys(users)) {
      detached[uid] = cloneUser(users[uid]);
    }
    return detached;
  }

  function replaceUsers(snapshot) {
    for (const uid of Object.keys(users)) {
      delete users[uid];
    }
    for (const uid of Object.keys(snapshot)) {
      users[uid] = cloneUser(snapshot[uid]);
    }
  }

  return { count, totalRecords, has, get, add, remove, allUsers, cloneUsers, replaceUsers };
}

module.exports = { createRegistry };
