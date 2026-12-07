'use strict';

const dom = require('./domain');

const METRICS = ['words', 'unique', 'avg_len', 'lexical', 'sentiment', 'rhyme',
  'repetition', 'lines'];
const SCALE_BP = 10000;

function ratioBp(numerator, denominator) {
  if (denominator <= 0) {
    return 0;
  }
  return Math.floor((numerator * SCALE_BP) / denominator);
}

function sentimentBp(song) {
  const diff = song.pos - song.neg;
  if (diff === 0 || song.words <= 0) {
    return 0;
  }
  const magnitude = Math.floor((Math.abs(diff) * SCALE_BP) / song.words);
  return diff > 0 ? magnitude : -magnitude;
}

function dominantWord(song) {
  const words = Object.keys(song.freq).sort();
  let bestWord = '';
  let bestCount = -1;
  for (let index = 0; index < words.length; index += 1) {
    const word = words[index];
    const count = song.freq[word];
    if (count > bestCount) {
      bestWord = word;
      bestCount = count;
    }
  }
  return bestWord;
}

function themeOf(song) {
  const top = dominantWord(song);
  if (top === '') {
    return 'GENERAL';
  }
  for (let index = 0; index < dom.THEME_WORDS.length; index += 1) {
    const entry = dom.THEME_WORDS[index];
    if (entry[1].has(top)) {
      return entry[0];
    }
  }
  return 'GENERAL';
}

function computeMetrics(song) {
  const unique = Object.keys(song.freq).length;
  let peak = 0;
  Object.keys(song.freq).forEach((word) => {
    if (song.freq[word] > peak) {
      peak = song.freq[word];
    }
  });
  return {
    lines: song.lines,
    words: song.words,
    unique,
    avg_len: ratioBp(song.letters, song.words),
    lexical: ratioBp(unique, song.words),
    sentiment: sentimentBp(song),
    rhyme: ratioBp(song.rhymes, song.lines - 1),
    repetition: ratioBp(peak, song.words),
  };
}

function metricValue(song, metric) {
  return computeMetrics(song)[metric];
}

function renderReport(song) {
  const stats = computeMetrics(song);
  return 'REPORT ' + song.sid + ' lines=' + stats.lines + ' words=' + stats.words
    + ' unique=' + stats.unique + ' avg_len_bp=' + stats.avg_len
    + ' lexical_bp=' + stats.lexical + ' sentiment_bp=' + stats.sentiment
    + ' rhyme_bp=' + stats.rhyme + ' repetition_bp=' + stats.repetition
    + ' theme=' + themeOf(song) + ' status=' + song.status
    + ' bpm=' + song.bpm + ' genre=' + song.genre;
}

function renderLeaderboard(metric, ranked) {
  const lines = ['LEADERBOARD metric=' + metric + ' count=' + ranked.length];
  for (let index = 0; index < ranked.length; index += 1) {
    const entry = ranked[index];
    lines.push('RANK ' + (index + 1) + ' id=' + entry[1] + ' value=' + entry[0]);
  }
  return lines;
}

module.exports = {
  METRICS, SCALE_BP, ratioBp, sentimentBp, dominantWord, themeOf,
  computeMetrics, metricValue, renderReport, renderLeaderboard,
};
