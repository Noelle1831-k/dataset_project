"use strict";

function computeStats(store) {
  const profiles = store.allProfiles();
  const users = profiles.length;
  if (users === 0) {
    return {
      users: 0, avg_age: 0, avg_interests: 0,
      cities: 0, top_interest: "-", top_count: 0,
    };
  }
  let totalAge = 0;
  let totalInterests = 0;
  const cities = new Set();
  for (const profile of profiles) {
    totalAge += profile.age;
    totalInterests += profile.interests.length;
    cities.add(profile.city);
  }
  let topInterest = "-";
  let topCount = 0;
  for (const profile of profiles) {
    for (const tag of profile.interests) {
      let count = 0;
      for (const other of profiles) {
        if (other.interests.includes(tag)) {
          count += 1;
        }
      }
      if (count > topCount ||
          (count === topCount && (topInterest === "-" || tag < topInterest))) {
        topInterest = tag;
        topCount = count;
      }
    }
  }
  return {
    users,
    avg_age: Math.floor(totalAge / users),
    avg_interests: Math.floor(totalInterests / users),
    cities: cities.size,
    top_interest: topInterest,
    top_count: topCount,
  };
}

function formatStats(stats) {
  return "STATS users=" + stats.users +
    " avg_age=" + stats.avg_age +
    " avg_interests=" + stats.avg_interests +
    " cities=" + stats.cities +
    " top_interest=" + stats.top_interest +
    " top_count=" + stats.top_count;
}

module.exports = { computeStats, formatStats };
