"use strict";

const { createAthlete, createEpisode } = require("./domain");

function createRegistry() {
  let athletes = {};
  let episodes = {};
  let nextEpisode = 1;

  function addAthlete(athlete) {
    athletes[athlete.athleteId] = athlete;
  }

  function addAthleteFrom(athleteId, sport, readiness, name) {
    addAthlete(createAthlete(athleteId, sport, readiness, name));
  }

  function addEpisode(athleteId, injury, severity, days, progress = 0) {
    const episodeId = "E" + String(nextEpisode);
    nextEpisode += 1;
    const episode = createEpisode(episodeId, athleteId, injury, severity, days, progress);
    episodes[episodeId] = episode;
    return episode;
  }

  function athlete(athleteId) {
    return Object.prototype.hasOwnProperty.call(athletes, athleteId) ? athletes[athleteId] : null;
  }

  function episode(episodeId) {
    return Object.prototype.hasOwnProperty.call(episodes, episodeId) ? episodes[episodeId] : null;
  }

  function compareText(left, right) {
    if (left < right) {
      return -1;
    }
    return left > right ? 1 : 0;
  }

  function episodesFor(athleteId) {
    return Object.values(episodes)
      .filter((item) => item.athleteId === athleteId)
      .sort((left, right) => compareText(left.episodeId, right.episodeId));
  }

  function allEpisodes() {
    return Object.values(episodes);
  }

  function allAthletes() {
    return Object.values(athletes);
  }

  function counts() {
    return { athletes: Object.keys(athletes).length, episodes: Object.keys(episodes).length };
  }

  function snapshot() {
    const athleteCopy = {};
    const episodeCopy = {};
    for (const [key, item] of Object.entries(athletes)) {
      athleteCopy[key] = [item.sport, item.readiness, item.name];
    }
    for (const [key, item] of Object.entries(episodes)) {
      episodeCopy[key] = [item.athleteId, item.injury, item.severity, item.days, item.progress];
    }
    return { athletes: athleteCopy, episodes: episodeCopy, nextEpisode };
  }

  function restore(snapshotValue) {
    athletes = {};
    episodes = {};
    for (const [key, data] of Object.entries(snapshotValue.athletes)) {
      athletes[key] = createAthlete(key, data[0], data[1], data[2]);
    }
    for (const [key, data] of Object.entries(snapshotValue.episodes)) {
      episodes[key] = createEpisode(key, data[0], data[1], data[2], data[3], data[4]);
    }
    nextEpisode = snapshotValue.nextEpisode;
  }

  return { addAthleteFrom, addEpisode, athlete, episode, episodesFor,
    allEpisodes, allAthletes, counts, snapshot, restore };
}

module.exports = { createRegistry };
