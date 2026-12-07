"use strict";

const { inRange, parseInteger, validIdent } = require("./lexer");

const THEMES = ["castle", "fable", "forest", "ocean", "space"];
const STATUSES = ["archived", "draft", "published"];

function validTheme(theme) {
  return THEMES.includes(theme);
}

function validStatus(status) {
  return STATUSES.includes(status);
}

function checkRanges(pages, minAge, maxAge) {
  return inRange(pages, 1, 200) && inRange(minAge, 1, 12)
    && inRange(maxAge, 1, 12) && minAge <= maxAge;
}

function createStory(storyId, title, theme, pages, minAge, maxAge) {
  if (!validIdent(storyId, 24) || !validIdent(title, 32)) {
    throw new Error("bad identifier");
  }
  if (!validTheme(theme) || !checkRanges(pages, minAge, maxAge)) {
    throw new Error("bad fields");
  }
  return {
    story_id: storyId, title, theme, pages, min_age: minAge, max_age: maxAge,
    status: "draft", rating_total: 0, rating_count: 0,
  };
}

function cloneStory(story) {
  return { ...story };
}

function scoreStory(story) {
  if (story.rating_count === 0) return 0;
  return Math.floor(story.rating_total * 10000 / story.rating_count);
}

function updateStory(story, field, raw) {
  const copy = cloneStory(story);
  if (field === "title") {
    if (!validIdent(raw, 32)) throw new Error("bad title");
    copy.title = raw;
  } else if (field === "theme") {
    if (!validTheme(raw)) throw new Error("bad theme");
    copy.theme = raw;
  } else if (field === "status") {
    if (!validStatus(raw)) throw new Error("bad status");
    copy.status = raw;
  } else if (field === "pages" || field === "min_age" || field === "max_age") {
    const value = parseInteger(raw);
    const [low, high] = field === "pages" ? [1, 200] : [1, 12];
    if (!inRange(value, low, high)) throw new Error("bad number");
    copy[field] = value;
    if (copy.min_age > copy.max_age) throw new Error("bad age range");
  } else {
    throw new Error("unknown field");
  }
  return copy;
}

function addRating(story, stars) {
  if (!inRange(stars, 1, 5)) throw new Error("bad stars");
  const copy = cloneStory(story);
  copy.rating_total += stars;
  copy.rating_count += 1;
  return copy;
}

module.exports = {
  THEMES, STATUSES, validTheme, validStatus, checkRanges,
  createStory, cloneStory, scoreStory, updateStory, addRating,
};
