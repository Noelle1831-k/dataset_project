// Deterministic multi-key ranking of territories by quota attainment.

const parser = require("./parser");

function attainment(item) {
  if (item.quota > 0) {
    return Math.floor((item.sales * 10000) / item.quota);
  }
  if (item.sales > 0) {
    return 10000;
  }
  return 0;
}

function zeroFlag(item) {
  return item.quota === 0 ? 1 : 0;
}

function compareRank(a, b) {
  const ba = attainment(a);
  const bb = attainment(b);
  if (ba !== bb) {
    return bb - ba;
  }
  const za = zeroFlag(a);
  const zb = zeroFlag(b);
  if (za !== zb) {
    return za - zb;
  }
  if (a.tid < b.tid) {
    return -1;
  }
  if (a.tid > b.tid) {
    return 1;
  }
  return 0;
}

function topItems(storeObj, limit) {
  const items = Array.from(storeObj.terrs.values());
  items.sort(compareRank);
  if (limit < items.length) {
    return items.slice(0, limit);
  }
  return items;
}

function cmdRank(storeObj, rest) {
  const tokens = parser.tokenize(rest);
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  const limit = parser.parseNonNegative(tokens[0]);
  if (limit === null) {
    return ["ERR ARGS"];
  }
  if (limit < 1) {
    return ["ERR DOMAIN"];
  }
  const picked = topItems(storeObj, limit);
  if (picked.length === 0) {
    return ["OK EMPTY"];
  }
  const lines = [];
  let pos = 1;
  for (const item of picked) {
    const bps = attainment(item);
    lines.push(
      "RANK " + pos + " " + item.tid + " " + bps + " " + item.sales + " " + item.quota
    );
    pos += 1;
  }
  return lines;
}

module.exports = { attainment, zeroFlag, compareRank, topItems, cmdRank };
