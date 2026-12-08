"use strict";

const { MAX_ARTISTS, artistScore, parseGenre } = require("./domain");
const { parseIntArg, ProtocolError } = require("./lexer");
const { activeArtists } = require("./registry");

function resolveLimit(parsed, fallback) {
  if (!Object.prototype.hasOwnProperty.call(parsed.args, "limit")) {
    return fallback;
  }
  return parseIntArg(parsed, "limit", 1, MAX_ARTISTS);
}

function applyLineupOrder(selected, mode) {
  if (mode === "name") {
    selected.sort((left, right) => {
      if (left.name !== right.name) return left.name < right.name ? -1 : 1;
      return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
    });
  } else if (mode === "fee") {
    selected.sort((left, right) => left.fee - right.fee || (left.id < right.id ? -1 : 1));
  } else if (mode === "draw") {
    selected.sort((left, right) => right.draw - left.draw || (left.id < right.id ? -1 : 1));
  } else {
    selected.sort((left, right) => artistScore(right) - artistScore(left) || (left.id < right.id ? -1 : 1));
  }
}

function evaluateLineup(registry, parsed) {
  const mode = parsed.args.sort ? parsed.args.sort.toLowerCase() : "name";
  if (!["name", "fee", "draw", "score"].includes(mode)) {
    throw new ProtocolError("ARG");
  }
  const genre = parsed.args.genre ? parseGenre(parsed.args.genre) : null;
  const selected = registry.artists.filter((artist) => genre === null || artist.genre === genre);
  applyLineupOrder(selected, mode);
  const limit = resolveLimit(parsed, MAX_ARTISTS);
  const lines = [`LINEUP count=${selected.length}`];
  for (const artist of selected.slice(0, limit)) {
    lines.push(`ROW id=${artist.id} name=${artist.name} genre=${artist.genre} fee=${artist.fee} `
      + `draw=${artist.draw} status=${artist.status} score=${artistScore(artist)}`);
  }
  return lines;
}

function evaluateLeaderboard(registry, parsed) {
  const limit = resolveLimit(parsed, 10);
  const ranked = activeArtists(registry).sort((left, right) => {
    const scoreDelta = artistScore(right) - artistScore(left);
    if (scoreDelta !== 0) return scoreDelta;
    if (left.draw !== right.draw) return right.draw - left.draw;
    return left.id < right.id ? -1 : 1;
  });
  const lines = [`LEADERBOARD count=${ranked.length}`];
  ranked.slice(0, limit).forEach((artist, index) => {
    lines.push(`RANK rank=${index + 1} id=${artist.id} score=${artistScore(artist)} `
      + `draw=${artist.draw} fee=${artist.fee}`);
  });
  return lines;
}

module.exports = { evaluateLineup, evaluateLeaderboard };
