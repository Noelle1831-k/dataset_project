"use strict";

const { ProtocolError, allowedArg, intArg, rejectUnknown } = require("./lexer");
const { GENRES, THEMES, songWords } = require("./domain");
const { calculateSong, metricValue, renderSong } = require("./metrics");

function createSearcher(registry) {
  function filter(fields) {
    rejectUnknown(fields, ["genre", "theme", "min_words", "max_words"]);
    const genre = allowedArg(fields, "genre", GENRES, false, null);
    const theme = allowedArg(fields, "theme", THEMES, false, null);
    const minimum = intArg(fields, "min_words", 0, 1000, false);
    const maximum = intArg(fields, "max_words", 0, 1000, false);
    if (minimum !== null && maximum !== null && minimum > maximum) {
      throw new ProtocolError("ARG");
    }
    const picked = [];
    for (const song of registry.ordered()) {
      const words = songWords(song).length;
      if (genre !== null && song.genre !== genre) {
        continue;
      }
      if (theme !== null && song.theme !== theme) {
        continue;
      }
      if (minimum !== null && words < minimum) {
        continue;
      }
      if (maximum !== null && words > maximum) {
        continue;
      }
      picked.push(song);
    }
    const lines = ["OK FILTER count=" + picked.length];
    for (const song of picked) {
      lines.push(renderSong(song));
    }
    return lines;
  }

  function leaderboard(fields) {
    rejectUnknown(fields, ["by", "top"]);
    const by = allowedArg(fields, "by", ["words", "tone", "rhyme", "repeat", "score"]);
    const top = intArg(fields, "top", 1, 20);
    const rows = [];
    for (const song of registry.ordered()) {
      const stats = calculateSong(song);
      rows.push({ id: song.sid, value: metricValue(stats, by) });
    }
    if (!rows.length) {
      throw new ProtocolError("EMPTY");
    }
    rows.sort((left, right) => {
      if (left.value !== right.value) {
        return right.value - left.value;
      }
      return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
    });
    const visible = rows.slice(0, top);
    const lines = ["OK LEADERBOARD by=" + by + " count=" + visible.length];
    for (let index = 0; index < visible.length; index += 1) {
      lines.push("RANK pos=" + (index + 1) + " id=" + visible[index].id + " value=" + visible[index].value);
    }
    return lines;
  }

  return { filter, leaderboard };
}

module.exports = { createSearcher };
