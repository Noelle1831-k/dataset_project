'use strict';

const { translation } = require('./store');

function textScore(text) {
  let words = 0;
  let letters = 0;
  let vowels = 0;
  let digits = 0;
  let inside = false;
  for (const ch of text) {
    if (ch === ' ') {
      inside = false;
      continue;
    }
    if (!inside) {
      words += 1;
      inside = true;
    }
    const low = ch.toLowerCase();
    if (low >= 'a' && low <= 'z') {
      letters += 1;
      if ('aeiou'.includes(low)) {
        vowels += 1;
      }
    } else if (ch >= '0' && ch <= '9') {
      digits += 1;
    }
  }
  const value = words * 40 + letters * 2 + vowels * 3 - digits * 8;
  return value > 0 ? value : 0;
}

function cueScore(cue, lang) {
  const text = translation(cue, lang);
  if (text === undefined) {
    return 0;
  }
  return textScore(text);
}

function rankCues(cues, lang, limit) {
  const ordered = cues.slice();
  ordered.sort((left, right) => {
    const scoreDelta = cueScore(right, lang) - cueScore(left, lang);
    if (scoreDelta !== 0) {
      return scoreDelta;
    }
    if (left.start !== right.start) {
      return left.start - right.start;
    }
    return left.idx - right.idx;
  });
  return ordered.slice(0, limit);
}

function bestCue(project, lang) {
  let best = null;
  let bestScore = -1;
  for (const cue of project.cues) {
    const score = cueScore(cue, lang);
    if (score > bestScore) {
      best = cue;
      bestScore = score;
    } else if (score === bestScore && best !== null) {
      if (cue.start < best.start ||
          (cue.start === best.start && cue.idx < best.idx)) {
        best = cue;
      }
    }
  }
  return [best, best === null ? 0 : bestScore];
}

module.exports = {
  textScore,
  cueScore,
  rankCues,
  bestCue
};
