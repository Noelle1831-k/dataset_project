"use strict";

const store = require("./store");

function compareRows(left, right) {
  if (left.date !== right.date) {
    return right.date - left.date;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function meetingRow(meeting, scoreFn) {
  const totals = store.noteTotals(meeting);
  return {
    id: meeting.id,
    date: meeting.date,
    status: store.statusText(meeting),
    attendees: meeting.attendees.length,
    notes: meeting.notes.length,
    minutes: totals.minutes,
    duration: totals.duration,
    score: scoreFn(meeting),
  };
}

function listMeetings(catalog, scope, scoreFn) {
  const rows = [];
  for (let index = 0; index < catalog.meetings.length; index += 1) {
    const meeting = catalog.meetings[index];
    const status = store.statusText(meeting);
    if (scope === "ALL" || scope === status) {
      rows.push(meetingRow(meeting, scoreFn));
    }
  }
  rows.sort(compareRows);
  return rows;
}

function filterDates(catalog, dateFrom, dateTo) {
  const selected = [];
  for (let index = 0; index < catalog.meetings.length; index += 1) {
    const meeting = catalog.meetings[index];
    if (meeting.date >= dateFrom && meeting.date <= dateTo) {
      selected.push(meeting);
    }
  }
  return selected;
}

module.exports = { compareRows, meetingRow, listMeetings, filterDates };
