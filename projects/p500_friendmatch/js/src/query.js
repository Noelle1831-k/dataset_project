"use strict";

function commonInterestCount(profile, tags) {
  let count = 0;
  for (const tag of tags) {
    if (profile.interests.includes(tag)) {
      count += 1;
    }
  }
  return count;
}

function sameCityCount(left, right) {
  return left.city === right.city ? 1 : 0;
}

function ageGap(left, right) {
  const gap = left.age - right.age;
  return gap < 0 ? -gap : gap;
}

function searchCandidates(store, tags, minAge, maxAge) {
  const results = [];
  for (const profile of store.allProfiles()) {
    if (profile.age < minAge || profile.age > maxAge) {
      continue;
    }
    const shared = commonInterestCount(profile, tags);
    if (shared === 0) {
      continue;
    }
    results.push({
      id: profile.id,
      age: profile.age,
      city: profile.city,
      shared,
    });
  }
  return results;
}

function selectRange(store, low, high) {
  const selected = [];
  for (const profile of store.allProfiles()) {
    if (low <= profile.age && profile.age <= high) {
      selected.push(profile);
    }
  }
  return selected;
}

module.exports = {
  commonInterestCount,
  sameCityCount,
  ageGap,
  searchCandidates,
  selectRange,
};
