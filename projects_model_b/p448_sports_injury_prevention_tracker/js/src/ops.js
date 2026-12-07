"use strict";

const { adviceFor, preventionScore, statusFor } = require("./domain");
const { asInt, asToken, unknownArg } = require("./lexer");
const { summarize } = require("./metrics");

function createOperations(registry) {
  function register(args, sport) {
    if (unknownArg(args, new Set(["id", "sport", "readiness", "name"])) !== null) {
      return { ok: false, lines: ["ERR BAD_ARG"] };
    }
    const id = asToken(args, "id");
    if (id.err !== null) {
      return { ok: false, lines: ["ERR " + id.err] };
    }
    const readiness = asInt(args, "readiness", 0, 100);
    if (readiness.err !== null) {
      return { ok: false, lines: ["ERR " + readiness.err] };
    }
    if (registry.athlete(id.value) !== null) {
      return { ok: false, lines: ["ERR DUP_ID"] };
    }
    let name = "";
    if (Object.prototype.hasOwnProperty.call(args, "name")) {
      const decoded = asToken(args, "name");
      if (decoded.err !== null) {
        return { ok: false, lines: ["ERR " + decoded.err] };
      }
      name = decoded.value;
    }
    registry.addAthleteFrom(id.value, sport, readiness.value, name);
    return { ok: true, lines: ["OK REGISTER athlete=" + id.value + " sport=" + sport +
      " readiness=" + String(readiness.value)] };
  }

  function log(args) {
    if (unknownArg(args, new Set(["athlete", "injury", "severity", "days"])) !== null) {
      return { ok: false, lines: ["ERR BAD_ARG"] };
    }
    const athleteId = asToken(args, "athlete");
    if (athleteId.err !== null) {
      return { ok: false, lines: ["ERR " + athleteId.err] };
    }
    const injury = asToken(args, "injury");
    if (injury.err !== null) {
      return { ok: false, lines: ["ERR " + injury.err] };
    }
    const severity = asInt(args, "severity", 1, 5);
    if (severity.err !== null) {
      return { ok: false, lines: ["ERR " + severity.err] };
    }
    const days = asInt(args, "days", 1, 365);
    if (days.err !== null) {
      return { ok: false, lines: ["ERR " + days.err] };
    }
    if (registry.athlete(athleteId.value) === null) {
      return { ok: false, lines: ["ERR NOT_FOUND"] };
    }
    const episode = registry.addEpisode(athleteId.value, injury.value,
      severity.value, days.value);
    return { ok: true, lines: ["OK LOG episode=" + episode.episodeId + " athlete=" +
      athleteId.value + " status=" + statusFor(episode.progress)] };
  }

  function update(args) {
    if (unknownArg(args, new Set(["episode", "progress"])) !== null) {
      return { ok: false, lines: ["ERR BAD_ARG"] };
    }
    const episodeId = asToken(args, "episode");
    if (episodeId.err !== null) {
      return { ok: false, lines: ["ERR " + episodeId.err] };
    }
    const progress = asInt(args, "progress", 0, 100);
    if (progress.err !== null) {
      return { ok: false, lines: ["ERR " + progress.err] };
    }
    const episode = registry.episode(episodeId.value);
    if (episode === null) {
      return { ok: false, lines: ["ERR NOT_FOUND"] };
    }
    episode.progress = progress.value;
    return { ok: true, lines: ["OK UPDATE episode=" + episodeId.value + " progress=" +
      String(progress.value) + " status=" + statusFor(progress.value)] };
  }

  function plan(args) {
    if (unknownArg(args, new Set(["athlete"])) !== null) {
      return { ok: false, lines: ["ERR BAD_ARG"] };
    }
    const athleteId = asToken(args, "athlete");
    if (athleteId.err !== null) {
      return { ok: false, lines: ["ERR " + athleteId.err] };
    }
    const athlete = registry.athlete(athleteId.value);
    if (athlete === null) {
      return { ok: false, lines: ["ERR NOT_FOUND"] };
    }
    const episodes = registry.episodesFor(athleteId.value);
    const score = preventionScore(athlete, episodes);
    const stats = summarize(episodes);
    const active = stats.open + stats.rehab;
    return { ok: true, lines: ["OK PLAN athlete=" + athleteId.value + " score=" + String(score) +
      " open=" + String(stats.open) + " rehab=" + String(stats.rehab) + " cleared=" +
      String(stats.cleared) + " avg_severity=" + String(stats.avgSeverity) +
      " median_days=" + String(stats.medianDays) + " advice=" + adviceFor(score, active)] };
  }

  return { register, log, update, plan };
}

module.exports = { createOperations };
