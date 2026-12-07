/* Predicate filtering and deterministic multi-key leaderboard selection. */
"use strict";

const lexer = require("./lexer");

const FILTERS = ["all", "alive", "destroyed", "critical"];
const SORTS = ["id", "hull", "threat", "bounty"];
const ORDERS = ["asc", "desc"];

function createQuery(args) {
  lexer.noExtraArgs(args, ["filter", "sort", "order", "limit"]);
  const filter = lexer.choiceArg(args, "filter", "all", FILTERS);
  const sortKey = lexer.choiceArg(args, "sort", "id", SORTS);
  const order = lexer.choiceArg(args, "order", "asc", ORDERS);
  const limit = lexer.intArg(args, "limit", 10, 1, 50);

  function accepts(enemy) {
    if (filter === "alive") {
      return enemy.hull > 0;
    }
    if (filter === "destroyed") {
      return enemy.hull <= 0;
    }
    if (filter === "critical") {
      return enemy.hull > 0 && enemy.hull <= enemy.threat * 5;
    }
    return true;
  }

  function matches(enemies) {
    return enemies.filter((enemy) => accepts(enemy));
  }

  function compare(left, right) {
    let direct;
    if (sortKey === "id") {
      direct = left.id < right.id ? -1 : 1;
    } else {
      direct = left[sortKey] - right[sortKey];
      if (direct === 0) {
        return left.id < right.id ? -1 : 1;
      }
    }
    if (order === "desc") {
      direct = -direct;
    }
    return direct;
  }

  function rank(enemies) {
    return matches(enemies).sort(compare);
  }

  function select(enemies) {
    return rank(enemies).slice(0, limit);
  }

  return { accepts, matches, rank, select };
}

module.exports = { createQuery };
