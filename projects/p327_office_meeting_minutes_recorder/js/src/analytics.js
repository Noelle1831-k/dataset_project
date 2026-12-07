"use strict";

const query = require("./query");

function computeStats(catalog, dateFrom, dateTo, scoreFn) {
  const selected = query.filterDates(catalog, dateFrom, dateTo);
  let totalScore = 0;
  let closedCount = 0;
  let attendeeCount = 0;
  let noteCount = 0;
  let minuteCount = 0;
  for (let index = 0; index < selected.length; index += 1) {
    const meeting = selected[index];
    totalScore += scoreFn(meeting);
    if (meeting.closed) {
      closedCount += 1;
    }
    attendeeCount += meeting.attendees.length;
    noteCount += meeting.notes.length;
    for (let noteIndex = 0; noteIndex < meeting.notes.length; noteIndex += 1) {
      minuteCount += meeting.notes[noteIndex].minutes;
    }
  }
  const count = selected.length;
  const meanScore = count > 0 ? Math.floor(totalScore / count) : 0;
  return {
    count,
    closed: closedCount,
    attendees: attendeeCount,
    notes: noteCount,
    minutes: minuteCount,
    meanScore,
  };
}

module.exports = { computeStats };
