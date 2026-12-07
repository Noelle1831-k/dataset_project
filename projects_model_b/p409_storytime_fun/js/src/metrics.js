"use strict";

const { THEMES } = require("./domain");

function meanFloor(total, count) {
  return count === 0 ? 0 : Math.floor(total / count);
}

function medianPages(pages) {
  if (pages.length === 0) return 0;
  const ordered = [...pages].sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function p90Pages(pages) {
  if (pages.length === 0) return 0;
  const ordered = [...pages].sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) * 90 / 100)];
}

function topTheme(stories) {
  const counts = { castle: 0, fable: 0, forest: 0, ocean: 0, space: 0 };
  for (const story of stories) counts[story.theme] += 1;
  if (stories.length === 0) return "-";
  let best = THEMES[0];
  for (const theme of THEMES) {
    if (counts[theme] > counts[best] || (counts[theme] === counts[best] && theme < best)) {
      best = theme;
    }
  }
  return best;
}

function formatStory(story, score, prefix = "STORY") {
  return `${prefix} id=${story.story_id} title=${story.title} theme=${story.theme} `
    + `pages=${story.pages} min_age=${story.min_age} max_age=${story.max_age} `
    + `status=${story.status} score=${score} ratings=${story.rating_count}`;
}

function formatRank(position, story, score) {
  return `RANK pos=${position} id=${story.story_id} score=${score} ratings=${story.rating_count}`;
}

function buildReport(stories, scoreOf) {
  const pages = stories.map((story) => story.pages);
  const statuses = { archived: 0, draft: 0, published: 0 };
  let stars = 0;
  let ratings = 0;
  let rated = 0;
  for (const story of stories) {
    statuses[story.status] += 1;
    stars += story.rating_total;
    ratings += story.rating_count;
    if (story.rating_count > 0) rated += 1;
  }
  const pagesTotal = pages.reduce((sum, value) => sum + value, 0);
  const ratingMean = ratings === 0 ? 0 : Math.floor(stars * 10000 / ratings);
  return `REPORT active=${stories.length} draft=${statuses.draft} `
    + `published=${statuses.published} archived=${statuses.archived} rated=${rated} `
    + `pages_total=${pagesTotal} pages_mean=${meanFloor(pagesTotal, pages.length)} `
    + `pages_median=${medianPages(pages)} pages_p90=${p90Pages(pages)} `
    + `rating_mean=${ratingMean} top_theme=${topTheme(stories)}`;
}

module.exports = {
  meanFloor, medianPages, p90Pages, topTheme, formatStory, formatRank, buildReport,
};
