"use strict";

function createRegistry() {
  const items = new Map();

  function get(storyId) {
    return items.get(storyId);
  }

  function add(story) {
    items.set(story.story_id, story);
  }

  function remove(storyId) {
    const story = items.get(storyId);
    if (story === undefined) return undefined;
    items.delete(storyId);
    return story;
  }

  function restore(story) {
    items.set(story.story_id, { ...story });
  }

  function activeCount() {
    return items.size;
  }

  function allStories() {
    return Array.from(items.values()).sort((a, b) =>
      a.story_id < b.story_id ? -1 : a.story_id > b.story_id ? 1 : 0);
  }

  function ratedCount() {
    let total = 0;
    for (const story of items.values()) {
      if (story.rating_count > 0) total += 1;
    }
    return total;
  }

  function statusCounts() {
    const counts = { archived: 0, draft: 0, published: 0 };
    for (const story of items.values()) counts[story.status] += 1;
    return counts;
  }

  return { get, add, remove, restore, activeCount, allStories, ratedCount, statusCounts };
}

module.exports = { createRegistry };
