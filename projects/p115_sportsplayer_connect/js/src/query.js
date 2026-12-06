"use strict";

const ranking = require("./ranking");


function overlapOf(first, second) {
  const left = first.start > second.start ? first.start : second.start;
  const right = first.end < second.end ? first.end : second.end;
  if (right <= left) {
    return 0;
  }
  return right - left;
}


function skillGap(first, second) {
  let gap = first.skill - second.skill;
  if (gap < 0) {
    gap = -gap;
  }
  return gap;
}


function buildCandidates(store, target) {
  const rows = [];
  for (let i = 0; i < store.players.length; i += 1) {
    const player = store.players[i];
    if (player.pid === target.pid) {
      continue;
    }
    if (player.sport !== target.sport) {
      continue;
    }
    const overlap = overlapOf(target, player);
    if (overlap <= 0) {
      continue;
    }
    const gap = skillGap(target, player);
    rows.push({ pid: player.pid, overlap: overlap, gap: gap,
      score: ranking.scoreOf(overlap, gap) });
  }
  return rows;
}


function compatiblePairCount(store) {
  let total = 0;
  const players = store.players;
  for (let i = 0; i < players.length - 1; i += 1) {
    for (let j = i + 1; j < players.length; j += 1) {
      if (players[i].sport !== players[j].sport) {
        continue;
      }
      if (overlapOf(players[i], players[j]) > 0) {
        total += 1;
      }
    }
  }
  return total;
}


function playersWithGames(store) {
  let count = 0;
  for (let i = 0; i < store.players.length; i += 1) {
    if (store.players[i].games > 0) {
      count += 1;
    }
  }
  return count;
}


module.exports = { overlapOf, skillGap, buildCandidates, compatiblePairCount, playersWithGames };
