"use strict";

const store = require("./store");

function meetingScore(meeting) {
  const weightSum = store.attendeeTotal(meeting);
  const totals = store.noteTotals(meeting);
  return weightSum * 100 + totals.minutes * 10 + totals.duration;
}

function rankRow(meeting) {
  return {
    id: meeting.id,
    date: meeting.date,
    score: meetingScore(meeting),
  };
}

function compareRanks(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.date !== right.date) {
    return left.date - right.date;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankRows(catalog) {
  const rows = [];
  for (let index = 0; index < catalog.meetings.length; index += 1) {
    rows.push(rankRow(catalog.meetings[index]));
  }
  rows.sort(compareRanks);
  return rows;
}

function topMeetings(catalog, limit) {
  const rows = rankRows(catalog);
  if (limit <= 0) {
    return [];
  }
  return rows.slice(0, limit);
}

module.exports = { meetingScore, rankRow, compareRanks, rankRows, topMeetings };
