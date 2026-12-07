"use strict";

const parser = require("./parser");
const query = require("./query");

function compareHeroes(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.hp !== b.hp) {
    return b.hp - a.hp;
  }
  return a.id - b.id;
}

function orderHeroes(state) {
  const candidates = query.rankCandidates(state);
  return candidates.slice().sort(compareHeroes);
}

function cmdRank(state, hist, args) {
  if (!parser.arityOk(args, 1)) {
    return ["ERR SYNTAX"];
  }
  const limit = parser.intArg(args, 0);
  if (limit === null) {
    return ["ERR INT"];
  }
  if (limit < 1 || limit > parser.MAX_HEROES) {
    return ["ERR RANGE"];
  }
  const ordered = orderHeroes(state);
  if (ordered.length === 0) {
    return ["RANK_EMPTY"];
  }
  const lines = [];
  let shown = 0;
  for (let i = 0; i < ordered.length; i++) {
    if (shown >= limit) {
      break;
    }
    shown += 1;
    const hero = ordered[i];
    lines.push("RANK " + shown + " " + hero.id + " score=" + hero.score +
      " hp=" + hero.hp + " alive=" + hero.alive);
  }
  return lines;
}

module.exports = { compareHeroes, orderHeroes, cmdRank };
