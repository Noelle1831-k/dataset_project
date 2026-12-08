"use strict";

function createRegistry() {
  const byId = Object.create(null);
  const order = [];
  let nextSeq = 1;

  function takeSeq() {
    const seq = nextSeq;
    nextSeq += 1;
    return seq;
  }

  function add(entity) {
    if (entity.ident in byId) {
      return false;
    }
    byId[entity.ident] = entity;
    order.push(entity.ident);
    return true;
  }

  function put(entity) {
    if (!(entity.ident in byId)) {
      order.push(entity.ident);
    }
    byId[entity.ident] = entity;
  }

  function remove(ident) {
    if (!(ident in byId)) {
      return false;
    }
    delete byId[ident];
    const position = order.indexOf(ident);
    if (position >= 0) {
      order.splice(position, 1);
    }
    return true;
  }

  function get(ident) {
    return byId[ident];
  }

  function allEntities() {
    return order.map((ident) => byId[ident]);
  }

  function countStatus(status) {
    let total = 0;
    for (const ident of order) {
      if (byId[ident].status === status) {
        total += 1;
      }
    }
    return total;
  }

  return { takeSeq, add, put, remove, get, allEntities, countStatus };
}

module.exports = { createRegistry };
