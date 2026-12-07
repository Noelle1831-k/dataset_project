"use strict";
const MEDIA = ["book", "music", "art", "film"];
const MIN_YEAR = 1000;
const MAX_YEAR = 2100;
const MIN_SCORE = 0;
const MAX_SCORE = 100;

function mediumOk(value) {
  return MEDIA.includes(value);
}

function makeItem(fields) {
  return Object.assign({}, fields);
}

function itemLine(item) {
  return "ITEM " + [item.id, item.title, item.medium, item.culture,
    item.year, item.score].join("|");
}

function parseEntity(args) {
  if (args.length !== 6) {
    return undefined;
  }
  const [id, title, medium, culture, yearText, scoreText] = args;
  const year = Number(yearText);
  const score = Number(scoreText);
  if (!Number.isInteger(year) || !Number.isInteger(score)) {
    return undefined;
  }
  if (!/^[-+]?\d+$/.test(yearText) || !/^[-+]?\d+$/.test(scoreText)) {
    return undefined;
  }
  if (year < MIN_YEAR || year > MAX_YEAR || score < MIN_SCORE || score > MAX_SCORE) {
    return undefined;
  }
  if (!mediumOk(medium) || title.length === 0 || culture.length === 0) {
    return undefined;
  }
  return makeItem({ id, title, medium, culture, year, score });
}

module.exports = { MEDIA, MIN_YEAR, MAX_YEAR, MIN_SCORE, MAX_SCORE,
  mediumOk, makeItem, itemLine, parseEntity };
