"use strict";

function copyAthlete(athlete) {
  return { athlete: athlete.athlete, sport: athlete.sport, position: athlete.position };
}

function copyRecord(record) {
  return {
    rec: record.rec, athlete: record.athlete, match: record.match, goals: record.goals,
    assists: record.assists, minutes: record.minutes, rating: record.rating
  };
}

function createRegistry() {
  let athletes = Object.create(null);
  let records = Object.create(null);
  let nextRec = 1;

  const registry = {
    snapshot() {
      const athleteCopy = Object.create(null);
      const recordCopy = Object.create(null);
      for (const key of Object.keys(athletes)) athleteCopy[key] = copyAthlete(athletes[key]);
      for (const key of Object.keys(records)) recordCopy[key] = copyRecord(records[key]);
      return { athletes: athleteCopy, records: recordCopy, nextRec };
    },
    restore(snapshot) {
      athletes = Object.create(null);
      records = Object.create(null);
      for (const key of Object.keys(snapshot.athletes)) athletes[key] = copyAthlete(snapshot.athletes[key]);
      for (const key of Object.keys(snapshot.records)) records[key] = copyRecord(snapshot.records[key]);
      nextRec = snapshot.nextRec;
    },
    clone() {
      const copy = createRegistry();
      copy.restore(registry.snapshot());
      return copy;
    },
    addAthlete(athlete) { athletes[athlete.athlete] = athlete; },
    getAthlete(athleteId) { return athletes[athleteId]; },
    nextRecordId() { const rec = nextRec; nextRec += 1; return rec; },
    addRecord(record) { records[String(record.rec)] = record; },
    getRecord(recId) { return records[String(recId)]; },
    removeRecord(recId) {
      const record = records[String(recId)];
      delete records[String(recId)];
      return record;
    },
    matchExists(athleteId, match) {
      for (const record of Object.values(records)) {
        if (record.athlete === athleteId && record.match === match) return true;
      }
      return false;
    },
    recordsFor(athleteId) {
      return Object.values(records).filter((record) => record.athlete === athleteId)
        .sort((left, right) => left.rec - right.rec);
    },
    aggregate(athleteId) {
      const rows = registry.recordsFor(athleteId);
      const total = { games: rows.length, goals: 0, assists: 0, minutes: 0, ratingSum: 0, score: 0 };
      for (const record of rows) {
        total.goals += record.goals;
        total.assists += record.assists;
        total.minutes += record.minutes;
        total.ratingSum += record.rating;
        total.score += record.goals * 100 + record.assists * 60 + record.minutes + record.rating * 10;
      }
      total.rating = total.games === 0 ? 0 : Math.floor(total.ratingSum / total.games);
      return total;
    },
    athleteCount() { return Object.keys(athletes).length; },
    recordCount() { return Object.keys(records).length; }
  };
  return registry;
}

module.exports = { createRegistry };
