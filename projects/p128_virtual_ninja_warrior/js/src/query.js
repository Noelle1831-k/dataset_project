"use strict";

const ranking = require("./ranking");
const store = require("./store");

function enemy_detail(state, enemyId) {
  const enemy = store.find_enemy(state, enemyId);
  if (enemy === null) {
    return ["ERR NO_TARGET"];
  }
  return [
    "ENEMY " + enemy.id + " hp=" + enemy.hp + "/" + enemy.max_hp +
      " armor=" + enemy.armor + " threat=" + enemy.threat + " alive=" + enemy.alive,
  ];
}

function top_report(state, k) {
  const picked = ranking.top_k(state, k);
  if (picked === null) {
    return ["ERR RANGE"];
  }
  const lines = [];
  let place = 1;
  for (const enemy of picked) {
    lines.push("TOP " + place + " " + enemy.id + " " + enemy.threat);
    place += 1;
  }
  lines.push("END TOP " + picked.length);
  return lines;
}

function range_report(state, low, high) {
  if (low > high) {
    return ["ERR RANGE"];
  }
  const hits = [];
  for (const enemy of store.alive_enemies(state)) {
    if (low <= enemy.threat && enemy.threat <= high) {
      hits.push(enemy);
    }
  }
  hits.sort((left, right) => left.id - right.id);
  const lines = [];
  for (const enemy of hits) {
    lines.push("RANGE " + enemy.id + " " + enemy.threat);
  }
  lines.push("END RANGE " + hits.length);
  return lines;
}

function dispatch(state, tokens, parse_int) {
  if (tokens.length < 2) {
    return ["ERR ARGS"];
  }
  const verb = tokens[1];
  if (verb === "TOP") {
    if (tokens.length !== 3) {
      return ["ERR ARGS"];
    }
    const k = parse_int(tokens[2]);
    if (k === null) {
      return ["ERR ARGS"];
    }
    return top_report(state, k);
  }
  if (verb === "RANGE") {
    if (tokens.length !== 4) {
      return ["ERR ARGS"];
    }
    const low = parse_int(tokens[2]);
    const high = parse_int(tokens[3]);
    if (low === null || high === null) {
      return ["ERR ARGS"];
    }
    return range_report(state, low, high);
  }
  if (tokens.length === 2) {
    const enemyId = parse_int(tokens[1]);
    if (enemyId === null) {
      return ["ERR ARGS"];
    }
    return enemy_detail(state, enemyId);
  }
  return ["ERR QUERY"];
}

module.exports = { enemy_detail, top_report, range_report, dispatch };
