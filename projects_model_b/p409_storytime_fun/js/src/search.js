"use strict";

const { scoreStory, validStatus, validTheme } = require("./domain");
const { parseInteger } = require("./lexer");

function filterStories(stories, criteria) {
  const matches = [];
  for (const story of stories) {
    if (criteria.theme !== null && story.theme !== criteria.theme) continue;
    if (criteria.status !== null && story.status !== criteria.status) continue;
    if (criteria.min_pages !== null && story.pages < criteria.min_pages) continue;
    if (criteria.max_pages !== null && story.pages > criteria.max_pages) continue;
    if (criteria.age !== null && !(story.min_age <= criteria.age
      && criteria.age <= story.max_age)) continue;
    matches.push(story);
  }
  matches.sort((a, b) => (a.story_id < b.story_id ? -1 : a.story_id > b.story_id ? 1 : 0));
  return matches;
}

function compareRank(a, b) {
  const scoreDelta = scoreStory(b) - scoreStory(a);
  if (scoreDelta !== 0) return scoreDelta;
  if (b.rating_count !== a.rating_count) return b.rating_count - a.rating_count;
  if (b.pages !== a.pages) return b.pages - a.pages;
  return a.story_id < b.story_id ? -1 : a.story_id > b.story_id ? 1 : 0;
}

function leaderboard(stories, limit) {
  const rated = stories.filter((story) => story.rating_count > 0);
  rated.sort(compareRank);
  return rated.slice(0, limit);
}

function parseFilter(pairs) {
  const criteria = {
    theme: null, min_pages: null, max_pages: null, age: null, status: null,
  };
  if ("theme" in pairs) {
    if (!validTheme(pairs.theme)) return null;
    criteria.theme = pairs.theme;
  }
  if ("status" in pairs) {
    if (!validStatus(pairs.status)) return null;
    criteria.status = pairs.status;
  }
  for (const key of ["min_pages", "max_pages", "age"]) {
    if (key in pairs) {
      const value = parseInteger(pairs[key]);
      if (value === null || value < 0) return null;
      criteria[key] = value;
    }
  }
  return criteria;
}

module.exports = { filterStories, compareRank, leaderboard, parseFilter };
