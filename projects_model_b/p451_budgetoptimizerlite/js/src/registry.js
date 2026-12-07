"use strict";

const domain = require("./domain");

function createRegistry() {
  const byId = new Map();
  let order = [];

  function has(ident) {
    return byId.has(ident);
  }

  function get(ident) {
    if (!byId.has(ident)) {
      return null;
    }
    return byId.get(ident);
  }

  function add(env) {
    if (!byId.has(env.ident)) {
      order.push(env.ident);
    }
    byId.set(env.ident, env);
  }

  function drop(ident) {
    if (!byId.has(ident)) {
      return null;
    }
    const env = byId.get(ident);
    byId.delete(ident);
    order = order.filter((key) => key !== ident);
    return env;
  }

  function count() {
    return order.length;
  }

  function items() {
    return order.map((key) => byId.get(key));
  }

  function load(envelopes) {
    byId.clear();
    order = [];
    envelopes.forEach((env) => add(env));
  }

  function totalLimit() {
    let total = 0;
    items().forEach((env) => {
      total += env.limit;
    });
    return total;
  }

  function totalSpent() {
    let total = 0;
    items().forEach((env) => {
      total += env.spent;
    });
    return total;
  }

  function countStatus(status) {
    let total = 0;
    items().forEach((env) => {
      if (domain.statusOf(env) === status) {
        total += 1;
      }
    });
    return total;
  }

  function spentValues() {
    return items().map((env) => env.spent);
  }

  return {
    has,
    get,
    add,
    drop,
    count,
    items,
    load,
    totalLimit,
    totalSpent,
    countStatus,
    spentValues,
  };
}

module.exports = { createRegistry };
