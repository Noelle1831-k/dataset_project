"use strict";

const parser = require("./parser");

const SEV_WEIGHT = 100;
const TIER_WEIGHT = 40;
const ALERT_WEIGHT = 25;
const OFFLINE_PENALTY = 60;

function risk_score(cam) {
  let score = cam.sevSum * SEV_WEIGHT;
  score += (6 - cam.tier) * TIER_WEIGHT;
  score += cam.alerts * ALERT_WEIGHT;
  if (cam.active === 0) {
    score += OFFLINE_PENALTY;
  }
  return score;
}

function compare_rank(a, b) {
  const score_a = risk_score(a);
  const score_b = risk_score(b);
  if (score_a !== score_b) {
    return score_b - score_a;
  }
  if (a.sevSum !== b.sevSum) {
    return b.sevSum - a.sevSum;
  }
  if (a.tier !== b.tier) {
    return a.tier - b.tier;
  }
  if (a.cid < b.cid) {
    return -1;
  }
  if (a.cid > b.cid) {
    return 1;
  }
  return 0;
}

function do_rank(state, tokens) {
  if (tokens.length !== 2 && tokens.length !== 3) {
    return ["ERR ARG_COUNT"];
  }
  const parsed = parser.parse_bounded(tokens[1], 0, 1000);
  if (parsed.code !== null) {
    return [parsed.code];
  }
  let zone = null;
  if (tokens.length === 3) {
    if (!parser.is_valid_id(tokens[2])) {
      return ["ERR BAD_ID"];
    }
    zone = tokens[2];
  }
  const pool = [];
  state.cams.forEach((cam) => {
    if (zone !== null && cam.zone !== zone) {
      return;
    }
    pool.push(cam);
  });
  pool.sort(compare_rank);
  const lines = [];
  let pos = 0;
  while (pos < pool.length && pos < parsed.value) {
    const cam = pool[pos];
    lines.push("RANK " + (pos + 1) + " " + cam.cid + " " + risk_score(cam));
    pos += 1;
  }
  if (lines.length === 0) {
    return ["NONE"];
  }
  return lines;
}

module.exports = {
  risk_score,
  compare_rank,
  do_rank,
};
