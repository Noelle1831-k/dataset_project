"use strict";

const { RARE_RARITY } = require("./domain");

function medianConf(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size === 0) {
    return 0;
  }
  if (size % 2 === 1) {
    return ordered[Math.floor(size / 2)];
  }
  return Math.floor((ordered[size / 2 - 1] + ordered[size / 2]) / 2);
}

function percentile90Conf(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size === 0) {
    return 0;
  }
  let index = Math.floor((9 * size + 9) / 10) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index > size - 1) {
    index = size - 1;
  }
  return ordered[index];
}

function summarize(registry, observations) {
  const total = observations.length;
  let units = 0;
  let points = 0;
  let confSum = 0;
  let rare = 0;
  const speciesIds = new Set();
  const habitats = {};
  for (const observation of observations) {
    units += observation.count;
    points += observation.points;
    confSum += observation.conf;
    const species = registry.getSpecies(observation.sid);
    if (species === undefined) {
      continue;
    }
    speciesIds.add(species.sid);
    if (species.rarity >= RARE_RARITY) {
      rare += 1;
    }
    habitats[species.habitat] = (habitats[species.habitat] || 0) + 1;
  }
  const meanBp = total > 0 ? Math.floor((confSum * 100) / total) : 0;
  let topHabitat = "none";
  const habitatNames = Object.keys(habitats);
  if (habitatNames.length > 0) {
    habitatNames.sort((left, right) => {
      if (habitats[left] !== habitats[right]) {
        return habitats[right] - habitats[left];
      }
      return left < right ? -1 : left > right ? 1 : 0;
    });
    topHabitat = habitatNames[0];
  }
  return {
    species: speciesIds.size,
    observations: total,
    units: units,
    points: points,
    mean_conf_bp: meanBp,
    median_conf: medianConf(observations.map((entry) => entry.conf)),
    p90_conf: percentile90Conf(observations.map((entry) => entry.conf)),
    rare_obs: rare,
    top_habitat: topHabitat,
  };
}

function renderReport(summary) {
  const keys = ["species", "observations", "units", "points", "mean_conf_bp",
    "median_conf", "p90_conf", "rare_obs", "top_habitat"];
  const parts = keys.map((key) => key + "=" + summary[key]);
  return "OK REPORT " + parts.join(" ");
}

function renderLeaderboard(rows) {
  const lines = ["OK LEADERBOARD count=" + rows.length];
  for (let index = 0; index < rows.length; index += 1) {
    const row = rows[index];
    lines.push("RANK pos=" + (index + 1) + " sid=" + row.sid + " name=" + row.name +
      " points=" + row.points + " observations=" + row.observations);
  }
  return lines;
}

module.exports = {
  medianConf: medianConf,
  percentile90Conf: percentile90Conf,
  summarize: summarize,
  renderReport: renderReport,
  renderLeaderboard: renderLeaderboard,
};
