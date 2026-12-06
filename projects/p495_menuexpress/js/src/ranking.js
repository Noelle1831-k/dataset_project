"use strict";

const parser = require("./parser");
const query = require("./query");

function scoreRows(st, tag) {
  const rows = [];
  for (let i = 0; i < st.rest.length; i += 1) {
    const rest = st.rest[i];
    const picked = query.dishesWithTag(st, rest.id, tag);
    if (picked.length === 0) {
      continue;
    }
    let priceSum = 0;
    let calSum = 0;
    let minPrep = -1;
    for (let j = 0; j < picked.length; j += 1) {
      const dish = picked[j];
      priceSum += dish.price;
      calSum += dish.cal;
      if (minPrep < 0 || dish.prep < minPrep) {
        minPrep = dish.prep;
      }
    }
    if (minPrep < 0) {
      minPrep = 0;
    }
    const count = picked.length;
    const score = Math.floor((priceSum * 100) / count)
      + Math.floor(calSum / count) - Math.floor(minPrep / 10);
    rows.push({ rid: rest.id, score: score, n: count,
      avg: Math.floor(priceSum / count) });
  }
  rows.sort(function (left, right) {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.n !== right.n) {
      return right.n - left.n;
    }
    if (left.rid < right.rid) {
      return -1;
    }
    return left.rid > right.rid ? 1 : 0;
  });
  return rows;
}

function rankCommand(st, hist, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const k = parser.parseInteger(args[0]);
  const tag = args[1];
  if (k === null || k < 1 || k > 50) {
    return "ERR BAD_NUM";
  }
  if (!parser.validTag(tag)) {
    return "ERR BAD_TAG";
  }
  const rows = scoreRows(st, tag);
  if (rows.length === 0) {
    return "ERR NO_MATCH";
  }
  let limit = k;
  if (limit > rows.length) {
    limit = rows.length;
  }
  const out = [];
  for (let pos = 0; pos < limit; pos += 1) {
    const row = rows[pos];
    out.push("RANK " + String(pos + 1) + " " + row.rid + " " + String(row.score)
      + " " + String(row.n) + " " + String(row.avg));
  }
  return out.join("\n");
}

function topRestaurant(st) {
  let best = null;
  for (let i = 0; i < st.rest.length; i += 1) {
    const rest = st.rest[i];
    const count = query.dishesOfRest(st, rest.id).length;
    if (count === 0) {
      continue;
    }
    if (best === null || count > best.n
      || (count === best.n && rest.id < best.rid)) {
      best = { rid: rest.id, n: count };
    }
  }
  return best;
}

module.exports = { scoreRows, rankCommand, topRestaurant };
