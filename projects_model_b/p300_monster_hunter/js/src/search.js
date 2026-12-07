"use strict";

const { ZONES } = require("./domain");
const { literal, parseInteger, requireKeys } = require("./lexer");

function compareId(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function filterTargets(repository, args) {
  requireKeys(args, [], ["zone", "min_threat", "sort", "limit"]);
  const zone = "zone" in args ? literal(args.zone, ZONES) : null;
  const minimum = "min_threat" in args ? parseInteger(args.min_threat, 0, 1000) : 0;
  const order = "sort" in args ? literal(args.sort, ["threat", "reward", "id"]) : "id";
  const limit = "limit" in args ? parseInteger(args.limit, 1, 10) : 10;
  const targets = repository.allMonsters().filter((monster) => {
    if (zone !== null && monster.zone !== zone) {
      return false;
    }
    return monster.threat >= minimum;
  });
  if (order === "threat") {
    targets.sort(
      (left, right) =>
        left.threat - right.threat ||
        right.reward - left.reward ||
        compareId(left, right),
    );
  } else if (order === "reward") {
    targets.sort(
      (left, right) =>
        right.reward - left.reward ||
        left.threat - right.threat ||
        compareId(left, right),
    );
  } else {
    targets.sort(compareId);
  }
  const shown = targets.slice(0, limit);
  const lines = [`FILTER count=${shown.length}`];
  for (const monster of shown) {
    lines.push(
      `${monster.id} zone=${monster.zone} threat=${monster.threat} reward=${monster.reward}`,
    );
  }
  return lines;
}

function leaderboard(repository, args) {
  requireKeys(args, [], ["top"]);
  const top = "top" in args ? parseInteger(args.top, 1, 10) : 5;
  const hunters = repository.allHunters().sort(
    (left, right) =>
      right.score - left.score || right.hunts - left.hunts || compareId(left, right),
  );
  const shown = hunters.slice(0, top);
  const lines = [`LEADERBOARD count=${shown.length}`];
  shown.forEach((hunter, index) => {
    lines.push(
      `${index + 1} ${hunter.id} score=${hunter.score} hunts=${hunter.hunts} rank=${hunter.rank}`,
    );
  });
  return lines;
}

module.exports = { filterTargets, leaderboard, compareId };
