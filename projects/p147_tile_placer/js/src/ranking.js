"use strict";

const parser = require("./parser");
const query = require("./query");

const NAMES = { 1: "SINGLE", 2: "PAIR", 3: "TRIO", 4: "QUAD" };

function buildMask(st, pid, letter) {
  const size = parser.BOARD_SIZE;
  const mask = [];
  for (let r = 0; r < size; r += 1) {
    const row = [];
    for (let c = 0; c < size; c += 1) {
      let blocked = st.owner(r, c) !== pid;
      if (!blocked && letter !== null && letter !== undefined) {
        blocked = st.cell(r, c) !== letter;
      }
      row.push(blocked);
    }
    mask.push(row);
  }
  return mask;
}

function componentSize(st, r, c) {
  const letter = st.cell(r, c);
  const owner = st.owner(r, c);
  const mask = buildMask(st, owner, letter);
  const cells = query.scanComponent(st, r, c, mask);
  return cells.length;
}

function componentsOf(st, pid) {
  const mask = buildMask(st, pid, null);
  const groups = [];
  for (let r = 0; r < parser.BOARD_SIZE; r += 1) {
    for (let c = 0; c < parser.BOARD_SIZE; c += 1) {
      if (mask[r][c]) {
        continue;
      }
      groups.push(query.scanComponent(st, r, c, mask));
    }
  }
  return groups;
}

function patternPoints(size, value) {
  let points = size * value;
  if (size >= 3) {
    points += size * 2;
  }
  return points;
}

function patternName(size) {
  if (size >= 5) {
    return "CLUSTER";
  }
  const label = NAMES[size];
  if (label === undefined) {
    return "SINGLE";
  }
  return label;
}

function bestPattern(st, pid) {
  const groups = componentsOf(st, pid);
  let best = null;
  for (let i = 0; i < groups.length; i += 1) {
    const group = groups[i];
    const size = group.length;
    const letter = st.cell(group[0][0], group[0][1]);
    const value = parser.TILE_VALUES[letter];
    const points = patternPoints(size, value);
    const name = patternName(size);
    if (best === null) {
      best = { name, points, size };
      continue;
    }
    if (points > best.points) {
      best = { name, points, size };
    } else if (points === best.points && size < best.size) {
      best = { name, points, size };
    } else if (points === best.points && size === best.size && name < best.name) {
      best = { name, points, size };
    }
  }
  if (best === null) {
    return { name: "NONE", points: 0 };
  }
  return { name: best.name, points: best.points };
}

function cmdPattern(st, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARGS";
  }
  const pid = parser.parsePid(args[0]);
  if (!st.validPid(pid)) {
    return "ERR BAD_PID";
  }
  const best = bestPattern(st, pid);
  return "PATTERN P" + String(pid) + " " + best.name + " " + String(best.points);
}

function cmdRank(st, args) {
  if (args.length !== 0) {
    return "ERR BAD_ARGS";
  }
  if (st.nPlayers === 0) {
    return "ERR NO_INIT";
  }
  const rows = [];
  for (let pid = 1; pid <= st.nPlayers; pid += 1) {
    rows.push({ pid, score: st.scores[pid] });
  }
  rows.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    return a.pid - b.pid;
  });
  const pieces = [];
  for (let i = 0; i < rows.length; i += 1) {
    pieces.push("P" + String(rows[i].pid) + ":" + String(rows[i].score));
  }
  return "RANK " + pieces.join(",");
}

module.exports = {
  buildMask,
  componentSize,
  componentsOf,
  patternPoints,
  patternName,
  bestPattern,
  cmdPattern,
  cmdRank,
};
