const SEASONS = ["SPRING", "SUMMER", "AUTUMN", "WINTER"];
const WEATHERS = ["SUNNY", "CLOUDY", "RAIN", "STORM"];
const CROPS = ["WHEAT", "CARROT", "CORN"];
const ANIMALS = ["CHICKEN", "COW", "SHEEP"];
const GOODS = ["WHEAT", "CARROT", "CORN", "EGG", "MILK", "WOOL"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function upper(token) {
  return token.toUpperCase();
}

function indexIn(names, token) {
  const name = token.toUpperCase();
  for (let i = 0; i < names.length; i += 1) {
    if (names[i] === name) {
      return i;
    }
  }
  return -1;
}

function weatherFor(day) {
  return WEATHERS[day % WEATHERS.length];
}

function nextSeason(season, day) {
  if (day > 0 && day % 30 === 0) {
    return (season + 1) % SEASONS.length;
  }
  return season;
}

function validName(names, token) {
  return indexIn(names, token) >= 0;
}

module.exports = {
  SEASONS, WEATHERS, CROPS, ANIMALS, GOODS,
  tokenize, parseInteger, upper, indexIn, weatherFor, nextSeason, validName,
};
