"use strict";

const { progressOf } = require("./store");

function listLines(store, category) {
  const rows = [];
  const ordered = store.sortedById();
  for (let i = 0; i < ordered.length; i += 1) {
    const skill = ordered[i];
    if (category !== null && skill.category !== category) {
      continue;
    }
    rows.push(
      "L " +
        skill.sid +
        " " +
        skill.category +
        " " +
        skill.difficulty +
        " " +
        progressOf(skill) +
        " " +
        skill.statusName()
    );
  }
  const total = rows.length;
  rows.push("END LIST " + total);
  return rows;
}

function searchLines(store, term) {
  const rows = [];
  const ordered = store.sortedById();
  for (let i = 0; i < ordered.length; i += 1) {
    const skill = ordered[i];
    if (skill.name.indexOf(term) >= 0 || skill.category.indexOf(term) >= 0) {
      rows.push("S " + skill.sid + " " + skill.name + " " + skill.category);
    }
  }
  const total = rows.length;
  rows.push("END SEARCH " + total);
  return rows;
}

function matchingCategory(store, category) {
  const hits = [];
  for (let i = 0; i < store.skills.length; i += 1) {
    if (store.skills[i].category === category) {
      hits.push(store.skills[i]);
    }
  }
  return hits;
}

module.exports = { listLines, searchLines, matchingCategory };
