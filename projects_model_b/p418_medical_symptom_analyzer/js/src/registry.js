"use strict";

const { MAX_RECORDS, copyCondition } = require("./domain");

function createRegistry() {
  const items = new Map();

  function sortedIds() {
    return Array.from(items.keys()).sort();
  }

  function values() {
    return sortedIds().map((cid) => items.get(cid));
  }

  function api() {
    return {
      count() {
        return items.size;
      },
      get(cid) {
        const cond = items.get(cid);
        return cond === undefined ? null : cond;
      },
      add(cond) {
        if (items.has(cond.cid) || items.size >= MAX_RECORDS) return false;
        items.set(cond.cid, cond);
        return true;
      },
      replace(cond) {
        if (!items.has(cond.cid)) return false;
        items.set(cond.cid, cond);
        return true;
      },
      remove(cid) {
        if (!items.has(cid)) return false;
        items.delete(cid);
        return true;
      },
      ids() {
        return sortedIds();
      },
      values,
      withSymptom(symptom) {
        return values().filter((cond) => cond.symptoms.indexOf(symptom) >= 0);
      },
      symptomUnion() {
        const union = new Set();
        items.forEach((cond) => cond.symptoms.forEach((sym) => union.add(sym)));
        return Array.from(union).sort();
      },
      snapshot() {
        return values().map(copyCondition);
      },
      restore(frame) {
        items.clear();
        for (let i = 0; i < frame.length; i += 1) {
          items.set(frame[i].cid, copyCondition(frame[i]));
        }
      },
    };
  }

  return api();
}

module.exports = { createRegistry };
