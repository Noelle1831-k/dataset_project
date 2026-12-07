"use strict";

const { MAX_COLORS, MAX_PROJECTS, rebuild } = require("./domain");

function createRegistry() {
  const projects = Object.create(null);
  const counters = { adds: 0, removes: 0 };

  function create(projectId) {
    projects[projectId] = [];
    return true;
  }

  function has(projectId) {
    return Object.prototype.hasOwnProperty.call(projects, projectId);
  }

  function colors(projectId) {
    return has(projectId) ? projects[projectId] : null;
  }

  function projectCount() {
    return Object.keys(projects).length;
  }

  function atCapacity() {
    return Object.keys(projects).length >= MAX_PROJECTS;
  }

  function find(projectId, hex) {
    const bucket = colors(projectId);
    if (bucket === null) {
      return null;
    }
    return bucket.find((color) => color.hex === hex) || null;
  }

  function add(projectId, color) {
    const bucket = colors(projectId);
    if (bucket === null || bucket.length >= MAX_COLORS) {
      return false;
    }
    bucket.push(color);
    counters.adds += 1;
    return true;
  }

  function update(projectId, hex, weight) {
    const color = find(projectId, hex);
    if (color === null) {
      return false;
    }
    color.weight = weight;
    return true;
  }

  function remove(projectId, hex) {
    const bucket = colors(projectId);
    if (bucket === null) {
      return false;
    }
    const index = bucket.findIndex((color) => color.hex === hex);
    if (index < 0) {
      return false;
    }
    bucket.splice(index, 1);
    counters.removes += 1;
    return true;
  }

  function snapshot(projectId) {
    const bucket = colors(projectId);
    if (bucket === null) {
      return [];
    }
    return bucket.map((color) => [color.hex, color.weight]);
  }

  function restore(projectId, pairs) {
    projects[projectId] = pairs.map(([hex, weight]) => rebuild(hex, weight));
    return projects[projectId].length;
  }

  function totalSwatches() {
    return Object.keys(projects).reduce(
      (total, projectId) => total + projects[projectId].length,
      0,
    );
  }

  return {
    create,
    has,
    colors,
    projectCount,
    atCapacity,
    find,
    add,
    update,
    remove,
    snapshot,
    restore,
    totalSwatches,
    counters,
  };
}

module.exports = { createRegistry };
