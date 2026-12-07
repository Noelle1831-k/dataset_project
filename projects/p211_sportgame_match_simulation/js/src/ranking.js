"use strict";

const prs = require("./parser");

function compare(left, right) {
  if (left.points !== right.points) {
    return left.points > right.points ? -1 : 1;
  }
  if (left.attack !== right.attack) {
    return left.attack > right.attack ? -1 : 1;
  }
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return 0;
}

function rankedPlayers(players) {
  const ordered = players.slice();
  let index = 0;
  while (index < ordered.length) {
    let best = index;
    let scan = index + 1;
    while (scan < ordered.length) {
      if (compare(ordered[scan], ordered[best]) < 0) {
        best = scan;
      }
      scan += 1;
    }
    if (best !== index) {
      const swap = ordered[index];
      ordered[index] = ordered[best];
      ordered[best] = swap;
    }
    index += 1;
  }
  return ordered;
}

function rankCommand(state, args) {
  if (!state.ready) {
    return ["ERR NOINIT"];
  }
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  let limit = prs.parseStrictInt(args[0], 1, 100);
  if (limit === null) {
    return ["ERR RANGE"];
  }
  const ordered = rankedPlayers(state.players);
  if (ordered.length === 0) {
    return ["RANK EMPTY"];
  }
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  const lines = [];
  for (let position = 0; position < limit; position += 1) {
    const player = ordered[position];
    lines.push("RANK " + (position + 1) + " " + player.name + " " +
      player.team + " " + player.points);
  }
  return lines;
}

module.exports = { compare, rankedPlayers, rankCommand };
