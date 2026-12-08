"use strict";
const { LexError } = require("./lexer");
const { makeStaff, makeMenu } = require("./domain");

function createRepository(game) {
  function findStaff(id) {
    return game.staff.find((item) => item.id === id) || null;
  }
  function findMenu(id) {
    return game.menu.find((item) => item.id === id) || null;
  }
  function addStaff(id, skill, wage) {
    if (findStaff(id)) throw new LexError("DUPLICATE");
    const item = makeStaff(id, skill, wage);
    game.staff.push(item);
    return item;
  }
  function addMenu(id, price, cost, quality) {
    if (findMenu(id)) throw new LexError("DUPLICATE");
    const item = makeMenu(id, price, cost, quality);
    game.menu.push(item);
    return item;
  }
  function removeStaff(id) {
    const item = findStaff(id);
    if (!item) throw new LexError("NOT_FOUND");
    game.staff = game.staff.filter((entry) => entry.id !== id);
  }
  function removeMenu(id) {
    const item = findMenu(id);
    if (!item) throw new LexError("NOT_FOUND");
    game.menu = game.menu.filter((entry) => entry.id !== id);
  }
  function wages() {
    let total = 0;
    for (const item of game.staff) total += item.wage;
    return total;
  }
  function skillTotal() {
    return game.staff.reduce((total, item) => total + item.skill, 0);
  }
  return { findStaff, findMenu, addStaff, addMenu, removeStaff, removeMenu, wages, skillTotal };
}

module.exports = { createRepository };
