"use strict";

const { scorePlayer } = require("./domain");

function createSearch() {
  function applyFilters(players, target, role, minScore) {
    const selected = [];
    for (const player of players) {
      const score = scorePlayer(player, target);
      if (role !== undefined && role !== null && player.role !== role) continue;
      if (score < minScore) continue;
      selected.push({ player, score });
    }
    return selected;
  }

  function rankPlayers(players, target, role, minScore) {
    const selected = applyFilters(players, target, role, minScore);
    selected.sort((left, right) => {
      if (right.score !== left.score) return right.score - left.score;
      if (right.player.goal !== left.player.goal) return right.player.goal - left.player.goal;
      if (right.player.res !== left.player.res) return right.player.res - left.player.res;
      return left.player.ident < right.player.ident ? -1 : 1;
    });
    return selected;
  }

  function topK(players, target, limit, role, minScore) {
    const ranked = rankPlayers(players, target, role, minScore);
    return { ranked: ranked.slice(0, limit), total: ranked.length };
  }

  return { applyFilters, rankPlayers, topK };
}

module.exports = { createSearch };
