'use strict';

const GENRES = ['pop', 'rock', 'rap', 'folk', 'jazz', 'electronic', 'classical', 'metal'];
const STATUS_ACTIVE = 'ACTIVE';
const STATUS_ARCHIVED = 'ARCHIVED';
const STATUSES = [STATUS_ACTIVE, STATUS_ARCHIVED];
const UPDATE_FIELDS = ['title', 'genre', 'bpm', 'status'];
const BPM_MIN = 20;
const BPM_MAX = 300;

const POSITIVE_WORDS = new Set([
  'love', 'joy', 'light', 'smile', 'dream', 'bright', 'warm', 'free', 'hope', 'sun',
  'gold', 'shine',
]);
const NEGATIVE_WORDS = new Set([
  'pain', 'cry', 'cold', 'dark', 'lost', 'fear', 'hate', 'break', 'alone', 'rain',
  'shadow',
]);
const THEME_WORDS = [
  ['LOVE', new Set(['love', 'heart', 'baby', 'kiss', 'stay'])],
  ['NIGHT', new Set(['night', 'dark', 'shadow', 'cold', 'moon'])],
  ['ANTHEM', new Set(['fire', 'burn', 'rise', 'fight', 'loud'])],
];

function isValidId(text) {
  if (text.length < 1 || text.length > 16) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const isDigit = code >= 48 && code <= 57;
    const isUpper = code >= 65 && code <= 90;
    const isLower = code >= 97 && code <= 122;
    if (!isDigit && !isUpper && !isLower && text[index] !== '_' && text[index] !== '-') {
      return false;
    }
  }
  return true;
}

function isValidTitle(text) {
  if (text.length < 1 || text.length > 40) {
    return false;
  }
  for (let index = 0; index < text.length; index += 1) {
    if (text.charCodeAt(index) < 33) {
      return false;
    }
  }
  return true;
}

function isValidGenre(text) {
  return GENRES.indexOf(text) >= 0;
}

function isValidStatus(text) {
  return STATUSES.indexOf(text) >= 0;
}

function isValidBpm(value) {
  return value >= BPM_MIN && value <= BPM_MAX;
}

function createSong(sid, title, genre, bpm, status) {
  return {
    sid, title, genre, bpm,
    status: status === undefined ? STATUS_ACTIVE : status,
    lines: 0, words: 0, letters: 0,
    freq: Object.create(null),
    pos: 0, neg: 0, rhymes: 0, suffix: '',
  };
}

function cloneSong(song) {
  const freq = Object.create(null);
  Object.keys(song.freq).forEach((word) => {
    freq[word] = song.freq[word];
  });
  return {
    sid: song.sid, title: song.title, genre: song.genre, bpm: song.bpm,
    status: song.status, lines: song.lines, words: song.words, letters: song.letters,
    freq, pos: song.pos, neg: song.neg, rhymes: song.rhymes, suffix: song.suffix,
  };
}

function appendLine(song, tokens, letters) {
  if (tokens.length === 0) {
    return false;
  }
  song.lines += 1;
  song.words += tokens.length;
  song.letters += letters;
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    song.freq[token] = (song.freq[token] || 0) + 1;
    if (POSITIVE_WORDS.has(token)) {
      song.pos += 1;
    } else if (NEGATIVE_WORDS.has(token)) {
      song.neg += 1;
    }
  }
  const suffix = tokens[tokens.length - 1].slice(-2);
  if (song.suffix !== '' && suffix === song.suffix) {
    song.rhymes += 1;
  }
  song.suffix = suffix;
  return true;
}

module.exports = {
  GENRES, STATUS_ACTIVE, STATUS_ARCHIVED, STATUSES, UPDATE_FIELDS, BPM_MIN, BPM_MAX,
  POSITIVE_WORDS, NEGATIVE_WORDS, THEME_WORDS, isValidId, isValidTitle,
  isValidGenre, isValidStatus, isValidBpm, createSong, cloneSong, appendLine,
};
