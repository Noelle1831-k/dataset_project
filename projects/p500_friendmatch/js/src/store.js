"use strict";

const MAX_PROFILES = 200;
const MAX_HISTORY = 64;

class Store {
  constructor() {
    this.profiles = new Map();
  }

  count() {
    return this.profiles.size;
  }

  exists(profileId) {
    return this.profiles.has(profileId);
  }

  get(profileId) {
    return this.profiles.get(profileId);
  }

  allProfiles() {
    const keys = Array.from(this.profiles.keys()).sort(compareIds);
    return keys.map((key) => this.profiles.get(key));
  }

  put(profile) {
    this.profiles.set(profile.id, profile);
  }

  remove(profileId) {
    return this.profiles.delete(profileId);
  }

  snapshot() {
    const state = {};
    for (const [key, profile] of this.profiles.entries()) {
      state[key] = {
        id: profile.id,
        name: profile.name,
        age: profile.age,
        city: profile.city,
        interests: profile.interests.slice(),
      };
    }
    return state;
  }

  restore(state) {
    this.profiles = new Map();
    for (const key of Object.keys(state)) {
      const profile = state[key];
      this.profiles.set(key, {
        id: profile.id,
        name: profile.name,
        age: profile.age,
        city: profile.city,
        interests: profile.interests.slice(),
      });
    }
  }
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = { Store, MAX_PROFILES, MAX_HISTORY, compareIds };
