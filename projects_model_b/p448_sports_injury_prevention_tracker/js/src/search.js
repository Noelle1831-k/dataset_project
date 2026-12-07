"use strict";

const { preventionScore, statusFor } = require("./domain");
const { asInt, unknownArg } = require("./lexer");
const { formatEpisode, formatRank, summarize } = require("./metrics");

const SPORTS = new Set(["running", "soccer", "basketball", "swimming", "cycling", "tennis"]);
const STATUSES = new Set(["open", "rehab", "cleared"]);

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function filterEpisodes(registry, args) {
  if (unknownArg(args, new Set(["sport", "status", "min_severity"])) !== null) {
    return { ok: false, lines: ["ERR BAD_ARG"] };
  }
  let sport = null;
  if (Object.prototype.hasOwnProperty.call(args, "sport")) {
    sport = args.sport.toLowerCase();
    if (!SPORTS.has(sport)) {
      return { ok: false, lines: ["ERR BAD_SPORT"] };
    }
  }
  let status = null;
  if (Object.prototype.hasOwnProperty.call(args, "status")) {
    status = args.status.toLowerCase();
    if (!STATUSES.has(status)) {
      return { ok: false, lines: ["ERR BAD_STATUS"] };
    }
  }
  const minimum = asInt(args, "min_severity", 1, 5, false);
  if (minimum.err !== null) {
    return { ok: false, lines: ["ERR " + minimum.err] };
  }
  const floor = minimum.value === null ? 1 : minimum.value;
  const selected = registry.allEpisodes().filter((episode) => {
    const athlete = registry.athlete(episode.athleteId);
    if (sport !== null && athlete.sport !== sport) {
      return false;
    }
    if (status !== null && statusFor(episode.progress) !== status) {
      return false;
    }
    return episode.severity >= floor;
  });
  selected.sort((left, right) => {
    if (left.severity !== right.severity) {
      return right.severity - left.severity;
    }
    if (left.days !== right.days) {
      return right.days - left.days;
    }
    return compareText(left.episodeId, right.episodeId);
  });
  const lines = ["OK FILTER count=" + String(selected.length)];
  for (const episode of selected) {
    lines.push(formatEpisode(episode));
  }
  return { ok: true, lines };
}

function leaderboard(registry, args) {
  if (unknownArg(args, new Set(["top", "sport"])) !== null) {
    return { ok: false, lines: ["ERR BAD_ARG"] };
  }
  const top = asInt(args, "top", 1, 20);
  if (top.err !== null) {
    return { ok: false, lines: ["ERR " + top.err] };
  }
  let sport = null;
  if (Object.prototype.hasOwnProperty.call(args, "sport")) {
    sport = args.sport.toLowerCase();
    if (!SPORTS.has(sport)) {
      return { ok: false, lines: ["ERR BAD_SPORT"] };
    }
  }
  const ranked = [];
  for (const athlete of registry.allAthletes()) {
    if (sport !== null && athlete.sport !== sport) {
      continue;
    }
    const episodes = registry.episodesFor(athlete.athleteId);
    ranked.push({ athlete, score: preventionScore(athlete, episodes),
      stats: summarize(episodes) });
  }
  ranked.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return compareText(left.athlete.athleteId, right.athlete.athleteId);
  });
  const chosen = ranked.slice(0, top.value);
  const lines = ["OK LEADERBOARD count=" + String(chosen.length)];
  chosen.forEach((row, index) => {
    lines.push(formatRank(index + 1, row.athlete.athleteId, row.score, row.stats));
  });
  return { ok: true, lines };
}

module.exports = { filterEpisodes, leaderboard, compareText };
