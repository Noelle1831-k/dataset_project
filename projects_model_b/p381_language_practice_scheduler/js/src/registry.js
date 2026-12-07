"use strict";

const { DomainError } = require("./domain");

function createRegistry() {
  const items = new Map();
  const order = [];
  const langCount = new Map();

  function add(session) {
    if (items.has(session.sid)) {
      throw new DomainError("DUP_ID");
    }
    items.set(session.sid, session);
    order.push(session.sid);
    langCount.set(session.lang, (langCount.get(session.lang) || 0) + 1);
    return session;
  }

  function replace(session) {
    items.set(session.sid, session);
    return session;
  }

  function restore(session) {
    if (items.has(session.sid)) {
      return replace(session);
    }
    items.set(session.sid, session);
    order.push(session.sid);
    langCount.set(session.lang, (langCount.get(session.lang) || 0) + 1);
    return session;
  }

  function get(sid) {
    return items.get(sid);
  }

  function requireEntity(sid) {
    const session = items.get(sid);
    if (session === undefined) {
      throw new DomainError("NO_ENTITY");
    }
    return session;
  }

  function remove(sid) {
    const session = requireEntity(sid);
    items.delete(sid);
    const index = order.indexOf(sid);
    if (index >= 0) {
      order.splice(index, 1);
    }
    const remaining = (langCount.get(session.lang) || 0) - 1;
    if (remaining <= 0) {
      langCount.delete(session.lang);
    } else {
      langCount.set(session.lang, remaining);
    }
    return session;
  }

  function all() {
    const out = [];
    for (const sid of order) {
      const session = items.get(sid);
      if (session !== undefined) {
        out.push(session);
      }
    }
    return out;
  }

  function count() {
    return items.size;
  }

  function byLang(lang) {
    return all().filter((session) => session.lang === lang);
  }

  return { add, replace, restore, get, require: requireEntity, remove, all, count, byLang };
}

module.exports = { createRegistry };
