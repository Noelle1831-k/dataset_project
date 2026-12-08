"use strict";

const { validateEntity } = require("./domain");
const { CommandError } = require("./lexer");

function createRegistry() {
  let items = Object.create(null);
  let scales = Object.create(null);

  function has(entityId) {
    return Object.prototype.hasOwnProperty.call(items, entityId);
  }

  function link(entity) {
    if (!scales[entity.scale]) {
      scales[entity.scale] = new Set();
    }
    scales[entity.scale].add(entity.id);
  }

  function unlink(entity) {
    const members = scales[entity.scale];
    if (members) {
      members.delete(entity.id);
      if (members.size === 0) {
        delete scales[entity.scale];
      }
    }
  }

  function add(entity) {
    if (!validateEntity(entity)) {
      throw new CommandError("ARG");
    }
    if (has(entity.id)) {
      throw new CommandError("DUPLICATE");
    }
    items[entity.id] = entity;
    link(entity);
  }

  function replace(entity) {
    if (!has(entity.id)) {
      throw new CommandError("NOT_FOUND");
    }
    if (!validateEntity(entity)) {
      throw new CommandError("ARG");
    }
    unlink(items[entity.id]);
    items[entity.id] = entity;
    link(entity);
  }

  function remove(entityId) {
    if (!has(entityId)) {
      throw new CommandError("NOT_FOUND");
    }
    const entity = items[entityId];
    delete items[entityId];
    unlink(entity);
    return entity;
  }

  function get(entityId) {
    return has(entityId) ? items[entityId] : undefined;
  }

  function requireEntity(entityId) {
    if (!has(entityId)) {
      throw new CommandError("NOT_FOUND");
    }
    return items[entityId];
  }

  function compareIds(left, right) {
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  }

  function allEntities() {
    return Object.keys(items).map((key) => items[key]).sort(compareIds);
  }

  function byScale(scale) {
    if (scale === null || scale === undefined) {
      return allEntities();
    }
    const members = scales[scale] || new Set();
    return Array.from(members).map((key) => items[key]).sort(compareIds);
  }

  function count() {
    return Object.keys(items).length;
  }

  function scaleCounts() {
    const result = Object.create(null);
    Object.keys(scales).sort().forEach((name) => {
      result[name] = scales[name].size;
    });
    return result;
  }

  function snapshot() {
    return Object.assign(Object.create(null), items);
  }

  function restore(checkpoint) {
    items = Object.assign(Object.create(null), checkpoint);
    scales = Object.create(null);
    Object.keys(items).forEach((key) => link(items[key]));
  }

  return {
    add, replace, remove, get, require: requireEntity,
    allEntities, byScale, count, scaleCounts, snapshot, restore
  };
}

module.exports = { createRegistry };
