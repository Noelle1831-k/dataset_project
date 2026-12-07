"use strict";

const { MODALITIES } = require("./domain");

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const items = Object.create(null);

  function has(ident) {
    return Object.prototype.hasOwnProperty.call(items, ident);
  }

  function add(study) {
    items[study.ident] = study;
  }

  function get(ident) {
    return has(ident) ? items[ident] : undefined;
  }

  function remove(ident) {
    if (!has(ident)) return undefined;
    const study = items[ident];
    delete items[ident];
    return study;
  }

  function count() {
    return Object.keys(items).length;
  }

  function studies() {
    return Object.values(items).sort((a, b) => compareIds(a.ident, b.ident));
  }

  function modalityCounts() {
    const counts = {};
    for (const name of MODALITIES) counts[name] = 0;
    for (const study of Object.values(items)) counts[study.modality] += 1;
    return counts;
  }

  function snapshot() {
    return studies();
  }

  function restore(source) {
    for (const ident of Object.keys(items)) delete items[ident];
    for (const study of source) items[study.ident] = study;
  }

  return { has, add, get, remove, count, studies, modalityCounts, snapshot, restore };
}

module.exports = { createRegistry, compareIds };
