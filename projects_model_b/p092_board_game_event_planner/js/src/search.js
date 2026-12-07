"use strict";

function createSearch() {
  function eligibleGames(registry, event, maxComplexity, maxMinutes) {
    const players = event.attendees.length;
    const candidates = [];
    for (const game of registry.gameCatalog.values()) {
      if (event.plans.some((plan) => plan.gameId === game.id)) {
        continue;
      }
      if (players < game.minPlayers || players > game.maxPlayers) {
        continue;
      }
      if (game.complexity > maxComplexity) {
        continue;
      }
      if (game.minutes > maxMinutes || game.minutes > event.duration) {
        continue;
      }
      candidates.push(game);
    }
    candidates.sort((left, right) => {
      if (left.complexity !== right.complexity) {
        return left.complexity - right.complexity;
      }
      if (left.minutes !== right.minutes) {
        return left.minutes - right.minutes;
      }
      return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
    });
    return candidates;
  }

  function topSessions(event, limit = 3) {
    const ordered = event.plans.slice().sort((left, right) => {
      if (left.complexity !== right.complexity) {
        return right.complexity - left.complexity;
      }
      if (left.minutes !== right.minutes) {
        return right.minutes - left.minutes;
      }
      return left.gameId < right.gameId ? -1 : left.gameId > right.gameId ? 1 : 0;
    });
    return ordered.slice(0, limit);
  }

  function renderRecommendations(eventId, games) {
    const lines = [`REC ${eventId} count=${games.length}`];
    for (const game of games) {
      lines.push(
        `GAME ${game.id} players=${game.minPlayers}-${game.maxPlayers} ` +
          `minutes=${game.minutes} complexity=${game.complexity}`,
      );
    }
    return lines;
  }

  function renderTop(eventId, plans) {
    const lines = [`TOP ${eventId} count=${plans.length}`];
    for (const plan of plans) {
      lines.push(
        `SESSION ${plan.seq} game=${plan.gameId} players=${plan.players} ` +
          `minutes=${plan.minutes} complexity=${plan.complexity}`,
      );
    }
    return lines;
  }

  return { eligibleGames, renderRecommendations, renderTop, topSessions };
}

module.exports = { createSearch };
