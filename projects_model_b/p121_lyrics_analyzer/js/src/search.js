'use strict';

const lexer = require('./lexer');
const dom = require('./domain');
const metrics = require('./metrics');

function buildFilters(pairs) {
  const filters = {};
  if ('genre' in pairs) {
    const genre = pairs.genre.toLowerCase();
    if (!dom.isValidGenre(genre)) {
      throw new Error('BAD_GENRE');
    }
    filters.genre = genre;
  }
  if ('status' in pairs) {
    const status = pairs.status.toUpperCase();
    if (!dom.isValidStatus(status)) {
      throw new Error('BAD_STATUS');
    }
    filters.status = status;
  }
  if ('min_bpm' in pairs) {
    let floor;
    try {
      floor = lexer.parseInteger(pairs.min_bpm);
    } catch (err) {
      throw new Error('BAD_BPM');
    }
    filters.minBpm = floor;
  }
  return filters;
}

function matches(song, filters) {
  if (filters.genre !== undefined && song.genre !== filters.genre) {
    return false;
  }
  if (filters.status !== undefined && song.status !== filters.status) {
    return false;
  }
  if (filters.minBpm !== undefined && song.bpm < filters.minBpm) {
    return false;
  }
  return true;
}

function select(registry, filters) {
  return registry.values().filter((song) => matches(song, filters));
}

function rank(songs, metric, top) {
  const scored = songs.map((song) => [metrics.metricValue(song, metric), song.sid]);
  scored.sort((left, right) => {
    if (left[0] !== right[0]) {
      return right[0] - left[0];
    }
    if (left[1] < right[1]) {
      return -1;
    }
    return left[1] > right[1] ? 1 : 0;
  });
  return scored.slice(0, top);
}

function leaderboard(registry, pairs) {
  const required = ['metric', 'top'];
  for (let index = 0; index < required.length; index += 1) {
    if (!(required[index] in pairs)) {
      return ['ERR MISSING_ARG'];
    }
  }
  const metric = pairs.metric.toLowerCase();
  if (metrics.METRICS.indexOf(metric) < 0) {
    return ['ERR BAD_METRIC'];
  }
  let top;
  try {
    top = lexer.parseInteger(pairs.top);
  } catch (err) {
    return ['ERR BAD_ARG'];
  }
  if (top < 1 || top > 50) {
    return ['ERR BAD_ARG'];
  }
  let filters;
  try {
    filters = buildFilters(pairs);
  } catch (err) {
    return ['ERR ' + err.message];
  }
  const ranked = rank(select(registry, filters), metric, top);
  return metrics.renderLeaderboard(metric, ranked);
}

module.exports = { buildFilters, matches, select, rank, leaderboard };
