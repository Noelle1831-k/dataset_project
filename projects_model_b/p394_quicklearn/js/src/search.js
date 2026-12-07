"use strict";

const { hasField, parseInteger, parseName } = require("./lexer");
const { compareEntries, parseFormat, quickScore, renderItem } = require("./domain");

function createSearch(repository) {
  function collect(fields) {
    const wantedId = parseName(fields, "id", 24);
    const wantedCategory = parseName(fields, "category", 20);
    const wantedLevel = parseInteger(fields, "level", 1, 5, undefined, false);
    const maxMinutes = parseInteger(fields, "max_minutes", 1, 600, undefined, false);
    const minRating = parseInteger(fields, "min_rating", 0, 10000, undefined, false);
    const wantedFormat = parseFormat(fields, false);
    const selected = [];
    for (const entry of repository.all()) {
      if (wantedId !== undefined && entry.id !== wantedId) continue;
      if (wantedCategory !== undefined && entry.category !== wantedCategory) continue;
      if (wantedLevel !== undefined && entry.level !== wantedLevel) continue;
      if (maxMinutes !== undefined && entry.minutes > maxMinutes) continue;
      if (minRating !== undefined && entry.rating < minRating) continue;
      if (wantedFormat !== undefined && entry.format !== wantedFormat) continue;
      selected.push(entry);
    }
    return selected.sort(compareEntries);
  }

  function filter(fields) {
    const matches = collect(fields);
    return {
      lines: [`OK FILTER count=${matches.length}`, ...matches.map(renderItem)],
      stop: false,
    };
  }

  function leaderboard(fields) {
    const top = parseInteger(fields, "top", 1, 50, 5, false);
    const category = parseName(fields, "category", 20);
    let eligible = repository.all();
    if (category !== undefined) {
      eligible = eligible.filter((entry) => entry.category === category);
    }
    const ranked = eligible.sort(compareEntries).slice(0, top);
    const lines = [`OK LEADERBOARD count=${ranked.length}`];
    for (let index = 0; index < ranked.length; index += 1) {
      lines.push(`RANK rank=${index + 1} id=${ranked[index].id}`
        + ` score=${quickScore(ranked[index])}`);
    }
    return { lines, stop: false };
  }

  return { collect, filter, leaderboard };
}

module.exports = { createSearch };
