"use strict";

const domain = require("./domain");

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const items = {};
  let mutationCount = 0;

  function add(project) {
    if (Object.prototype.hasOwnProperty.call(items, project.ident)) {
      return false;
    }
    items[project.ident] = project;
    mutationCount += 1;
    return true;
  }

  function put(project) {
    if (!Object.prototype.hasOwnProperty.call(items, project.ident)) {
      return false;
    }
    items[project.ident] = project;
    mutationCount += 1;
    return true;
  }

  function get(ident) {
    return Object.prototype.hasOwnProperty.call(items, ident) ? items[ident] : undefined;
  }

  function remove(ident) {
    if (!Object.prototype.hasOwnProperty.call(items, ident)) {
      return undefined;
    }
    const project = items[ident];
    delete items[ident];
    mutationCount += 1;
    return project;
  }

  function count() {
    return Object.keys(items).length;
  }

  function allProjects() {
    return Object.keys(items).sort(compareText).map((key) => items[key]);
  }

  function snapshot() {
    return { ...items };
  }

  function restore(state) {
    for (const key of Object.keys(items)) {
      delete items[key];
    }
    for (const key of Object.keys(state)) {
      items[key] = state[key];
    }
  }

  function totalMinutes() {
    let total = 0;
    for (const project of Object.values(items)) {
      total += domain.estimate(project).total;
    }
    return total;
  }

  return {
    add,
    put,
    get,
    remove,
    count,
    allProjects,
    snapshot,
    restore,
    totalMinutes,
    mutationCount: () => mutationCount,
  };
}

module.exports = { createRegistry, compareText };
