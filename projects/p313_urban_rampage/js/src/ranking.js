const parser = require("./parser");

const KEYS = ["heat", "crimes", "crew", "level"];

function keyValue(node, key) {
  if (key === "heat") {
    return node.heat;
  }
  if (key === "crimes") {
    return node.crimes;
  }
  if (key === "crew") {
    return node.crew;
  }
  return node.level;
}

function compare(a, b, key) {
  const va = keyValue(a, key);
  const vb = keyValue(b, key);
  if (va !== vb) {
    return va > vb ? -1 : 1;
  }
  if (a.crimes !== b.crimes) {
    return a.crimes > b.crimes ? -1 : 1;
  }
  if (a.did !== b.did) {
    return a.did < b.did ? -1 : 1;
  }
  return 0;
}

function sortNodes(nodes, key) {
  const result = nodes.slice();
  let i = 1;
  while (i < result.length) {
    const cur = result[i];
    let j = i - 1;
    while (j >= 0 && compare(result[j], cur, key) > 0) {
      result[j + 1] = result[j];
      j -= 1;
    }
    result[j + 1] = cur;
    i += 1;
  }
  return result;
}

function rank(world, tokens) {
  if (tokens.length !== 3) {
    return ["ERR RANK_ARGS"];
  }
  const k = parser.parseInteger(tokens[1]);
  const key = tokens[2];
  if (KEYS.indexOf(key) < 0) {
    return ["ERR RANK_KEY"];
  }
  if (k === null || k < 1 || k > 64) {
    return ["ERR RANK_K"];
  }
  let ordered = sortNodes(world.ordered(), key);
  if (k < ordered.length) {
    ordered = ordered.slice(0, k);
  }
  const lines = ["RANK " + ordered.length];
  let pos = 1;
  for (let i = 0; i < ordered.length; i += 1) {
    const node = ordered[i];
    lines.push("R " + pos + " " + node.did + " " + keyValue(node, key) + " " + node.crimes);
    pos += 1;
  }
  return lines;
}

module.exports = { KEYS, keyValue, compare, sortNodes, rank };
