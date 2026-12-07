"use strict";

// Stateful command engine built as a closure over registry and journal.
const domain = require("./domain");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const {
  arityBetween,
  decodeRequired,
  exactArity,
  parseInteger,
  validId
} = require("./lexer");

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_ARG = "ERR ARG";

function createOperationEngine() {
  let registry = createRegistry();
  const journal = createJournal();

  function register(tokens) {
    if (!exactArity(tokens, 3)) {
      return [ERR_SYNTAX];
    }
    const videoId = tokens[1];
    if (!validId(videoId)) {
      return [ERR_ARG];
    }
    const decoded = parseInteger(tokens[2]);
    if (decoded.error !== null) {
      return [decoded.error];
    }
    if (!domain.validDuration(decoded.value)) {
      return ["ERR RANGE"];
    }
    if (registry.getVideo(videoId) !== undefined) {
      return ["ERR EXISTS"];
    }
    journal.record(registry);
    const video = domain.createVideo(videoId, decoded.value);
    registry.addVideo(video);
    return metrics.formatRegistered(video);
  }

  function add(tokens) {
    if (!exactArity(tokens, 6)) {
      return [ERR_SYNTAX];
    }
    const videoId = tokens[1];
    const sid = tokens[2];
    if (!validId(videoId) || !validId(sid)) {
      return [ERR_ARG];
    }
    const decoded = decodeRequired(tokens.slice(3));
    if (decoded.error !== null) {
      return [decoded.error];
    }
    const [start, end, score] = decoded.values;
    const video = registry.getVideo(videoId);
    if (video === undefined) {
      return ["ERR NOTFOUND"];
    }
    if (!domain.validInterval(start, end, video.duration)) {
      return ["ERR RANGE"];
    }
    if (!domain.validScore(score)) {
      return ["ERR RANGE"];
    }
    if (video.segments.has(sid)) {
      return ["ERR EXISTS"];
    }
    if (video.count() >= domain.MAX_SEGMENTS) {
      return ["ERR RANGE"];
    }
    journal.record(registry);
    const segment = domain.createSegment(sid, start, end, score);
    video.segments.set(sid, segment);
    return metrics.formatAdded(video, segment);
  }

  function update(tokens) {
    if (!exactArity(tokens, 4)) {
      return [ERR_SYNTAX];
    }
    const videoId = tokens[1];
    const sid = tokens[2];
    if (!validId(videoId) || !validId(sid)) {
      return [ERR_ARG];
    }
    const decoded = parseInteger(tokens[3]);
    if (decoded.error !== null) {
      return [decoded.error];
    }
    if (!domain.validScore(decoded.value)) {
      return ["ERR RANGE"];
    }
    const video = registry.getVideo(videoId);
    if (video === undefined) {
      return ["ERR NOTFOUND"];
    }
    const segment = domain.findSegment(video, sid);
    if (segment === undefined) {
      return ["ERR NOTFOUND"];
    }
    journal.record(registry);
    segment.score = decoded.value;
    return metrics.formatUpdated(video, segment);
  }

  function remove(tokens) {
    if (!exactArity(tokens, 3)) {
      return [ERR_SYNTAX];
    }
    const videoId = tokens[1];
    const sid = tokens[2];
    if (!validId(videoId) || !validId(sid)) {
      return [ERR_ARG];
    }
    const video = registry.getVideo(videoId);
    if (video === undefined) {
      return ["ERR NOTFOUND"];
    }
    if (!video.segments.has(sid)) {
      return ["ERR NOTFOUND"];
    }
    journal.record(registry);
    video.segments.delete(sid);
    return metrics.formatRemoved(video, sid);
  }

  function rollback(tokens) {
    if (!exactArity(tokens, 2)) {
      return [ERR_SYNTAX];
    }
    const decoded = parseInteger(tokens[1]);
    if (decoded.error !== null) {
      return [decoded.error];
    }
    if (decoded.value < 1 || decoded.value > 1000) {
      return ["ERR RANGE"];
    }
    const restored = journal.rollback(decoded.value);
    if (restored === null) {
      return ["ERR EMPTY"];
    }
    registry = restored;
    return metrics.formatRollback(decoded.value, registry);
  }

  function report(tokens) {
    if (!exactArity(tokens, 3)) {
      return [ERR_SYNTAX];
    }
    const videoId = tokens[1];
    if (!validId(videoId)) {
      return [ERR_ARG];
    }
    const decoded = parseInteger(tokens[2]);
    if (decoded.error !== null) {
      return [decoded.error];
    }
    const video = registry.getVideo(videoId);
    if (video === undefined) {
      return ["ERR NOTFOUND"];
    }
    if (decoded.value < 100 || decoded.value > video.duration) {
      return ["ERR RANGE"];
    }
    const reel = search.selectReel(video, decoded.value);
    if (reel.selected.length === 0) {
      return ["ERR EMPTY"];
    }
    return metrics.formatReel(video, reel.selected, reel.used);
  }

  function leaderboard(tokens) {
    if (!arityBetween(tokens, 2, 4)) {
      return [ERR_SYNTAX];
    }
    const topK = parseInteger(tokens[1]);
    if (topK.error !== null) {
      return [topK.error];
    }
    let minTotal = 0;
    let minSegments = 0;
    if (tokens.length >= 3) {
      const decoded = parseInteger(tokens[2]);
      if (decoded.error !== null) {
        return [decoded.error];
      }
      minTotal = decoded.value;
    }
    if (tokens.length === 4) {
      const decoded = parseInteger(tokens[3]);
      if (decoded.error !== null) {
        return [decoded.error];
      }
      minSegments = decoded.value;
    }
    if (topK.value < 1 || topK.value > 100) {
      return ["ERR RANGE"];
    }
    if (minTotal < 0 || minTotal > 1000000000) {
      return ["ERR RANGE"];
    }
    if (minSegments < 0 || minSegments > 1000) {
      return ["ERR RANGE"];
    }
    const rows = search.rankVideos(registry, topK.value, minTotal, minSegments);
    return metrics.formatLeaderboard(rows);
  }

  function dispatch(tokens) {
    switch (tokens[0]) {
      case "REGISTER":
        return register(tokens);
      case "ADD":
        return add(tokens);
      case "UPDATE":
        return update(tokens);
      case "REMOVE":
        return remove(tokens);
      case "ROLLBACK":
        return rollback(tokens);
      case "REPORT":
        return report(tokens);
      case "LEADERBOARD":
        return leaderboard(tokens);
      default:
        return [ERR_SYNTAX];
    }
  }

  return { dispatch };
}

module.exports = { createOperationEngine };
