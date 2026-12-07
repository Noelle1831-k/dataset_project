"use strict";

const { statusFor } = require("./domain");

function summarize(episodes) {
  let total = 0;
  let open = 0;
  let rehab = 0;
  let cleared = 0;
  let severityTotal = 0;
  const days = [];
  for (const episode of episodes) {
    total += 1;
    severityTotal += episode.severity;
    days.push(episode.days);
    const status = statusFor(episode.progress);
    if (status === "open") {
      open += 1;
    } else if (status === "rehab") {
      rehab += 1;
    } else {
      cleared += 1;
    }
  }
  let avgSeverity = 0;
  let medianDays = 0;
  if (total > 0) {
    avgSeverity = Math.floor(severityTotal / total);
    days.sort((left, right) => left - right);
    const middle = Math.floor(total / 2);
    if (total % 2 === 1) {
      medianDays = days[middle];
    } else {
      medianDays = Math.floor((days[middle - 1] + days[middle]) / 2);
    }
  }
  return { total, open, rehab, cleared, avgSeverity, medianDays };
}

function formatEpisode(episode) {
  return "EP " + episode.episodeId + " athlete=" + episode.athleteId + " injury=" +
    episode.injury + " severity=" + String(episode.severity) + " days=" +
    String(episode.days) + " status=" + statusFor(episode.progress) + " progress=" +
    String(episode.progress);
}

function formatRank(rank, athleteId, score, stats) {
  return "RANK " + String(rank) + " " + athleteId + " score=" + String(score) +
    " open=" + String(stats.open) + " rehab=" + String(stats.rehab) +
    " cleared=" + String(stats.cleared);
}

module.exports = { summarize, formatEpisode, formatRank };
