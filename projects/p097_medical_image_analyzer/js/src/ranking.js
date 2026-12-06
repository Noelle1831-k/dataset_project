// Deterministic multi-key ranking and top-K selection.
const { tierOf } = require("./parser");
const { parseRankArgs } = require("./query");

function rankAll(lesions) {
  return lesions.slice().sort((a, b) => {
    if (a.sevBp !== b.sevBp) {
      return b.sevBp - a.sevBp;
    }
    if (a.area !== b.area) {
      return b.area - a.area;
    }
    if (a.lid < b.lid) {
      return -1;
    } else if (a.lid > b.lid) {
      return 1;
    }
    return 0;
  });
}

function topK(lesions, k) {
  const ordered = rankAll(lesions);
  const limit = k < ordered.length ? k : ordered.length;
  const trimmed = [];
  for (let i = 0; i < limit; i++) {
    trimmed.push(ordered[i]);
  }
  return trimmed;
}

function cmdRank(store, args) {
  const k = parseRankArgs(args);
  if (k === null) {
    return "ERR ARG";
  }
  const lesions = store.allLesions();
  if (lesions.length === 0) {
    return "RANK EMPTY";
  }
  const lines = [];
  const picked = topK(lesions, k);
  for (let i = 0; i < picked.length; i++) {
    const lesion = picked[i];
    lines.push("RANK " + (i + 1) + " " + lesion.lid + " " + lesion.sid + " " + lesion.sevBp);
  }
  return lines.join("\n");
}

function bestOf(lesions) {
  if (lesions.length === 0) {
    return null;
  }
  return rankAll(lesions)[0];
}

function worstTier(lesions) {
  if (lesions.length === 0) {
    return "MINIMAL";
  }
  return tierOf(rankAll(lesions)[0].sevBp);
}

function averageArea(lesions) {
  if (lesions.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < lesions.length; i++) {
    total += lesions[i].area;
  }
  return Math.floor(total / lesions.length);
}

module.exports = { rankAll, topK, cmdRank, bestOf, worstTier, averageArea };
