"use strict";
// State transitions guarded by validation before any mutation.
const { clamp, parseInteger, validId, validText } = require("./parser");
const {
  MAX_INSTRUCTORS, MAX_CLASSES, addClass, addInstructor,
  bookedCount, findClass, findInstructor,
} = require("./store");
const { pushHistory } = require("./history");

function hire(state, args) {
  if (args.length !== 4) {
    return "ERR SYNTAX";
  }
  const instructorId = args[0];
  const name = args[1];
  if (!validId(instructorId) || !validText(name, 31)) {
    return "ERR SYNTAX";
  }
  const skill = parseInteger(args[2], 0, 100);
  const rate = parseInteger(args[3], 1, 100000);
  if (skill === null || rate === null) {
    return "ERR RANGE";
  }
  if (findInstructor(state, instructorId) !== null) {
    return "ERR DUPLICATE";
  }
  if (state.instructors.length >= MAX_INSTRUCTORS) {
    return "ERR CAPACITY";
  }
  const cost = 100 + rate * 2;
  if (state.cash < cost) {
    return "ERR CASH";
  }
  pushHistory(state, "HIRE " + instructorId);
  state.cash -= cost;
  addInstructor(state, instructorId, name, skill, rate);
  return "OK HIRED " + instructorId + " " + String(skill) + " cost=" + String(cost);
}

function openClass(state, args) {
  if (args.length !== 5) {
    return "ERR SYNTAX";
  }
  const classId = args[0];
  const title = args[1];
  const instructorId = args[2];
  if (!validId(classId) || !validText(title, 47) || !validId(instructorId)) {
    return "ERR SYNTAX";
  }
  const price = parseInteger(args[3], 1, 100000);
  const capacity = parseInteger(args[4], 1, 20);
  if (price === null || capacity === null) {
    return "ERR RANGE";
  }
  if (findClass(state, classId) !== null) {
    return "ERR DUPLICATE";
  }
  if (findInstructor(state, instructorId) === null) {
    return "ERR NOT_FOUND";
  }
  if (state.classes.length >= MAX_CLASSES) {
    return "ERR CAPACITY";
  }
  const cost = 50 + capacity * 10;
  if (state.cash < cost) {
    return "ERR CASH";
  }
  pushHistory(state, "OPEN " + classId);
  state.cash -= cost;
  addClass(state, classId, title, instructorId, price, capacity);
  return "OK OPENED " + classId + " cap=" + String(capacity) + " cost=" + String(cost);
}

function book(state, args) {
  if (args.length !== 2) {
    return "ERR SYNTAX";
  }
  const classId = args[0];
  const student = args[1];
  if (!validId(classId) || !validText(student, 31)) {
    return "ERR SYNTAX";
  }
  const record = findClass(state, classId);
  if (record === null) {
    return "ERR NOT_FOUND";
  }
  if (bookedCount(record) >= record.capacity) {
    return "ERR FULL";
  }
  if (record.bookings.includes(student)) {
    return "ERR ALREADY_BOOKED";
  }
  pushHistory(state, "BOOK " + classId);
  record.bookings.push(student);
  return "OK BOOKED " + classId + " count=" + String(record.bookings.length);
}

function runClass(state, args) {
  if (args.length !== 1 || !validId(args[0])) {
    return "ERR SYNTAX";
  }
  const classId = args[0];
  const record = findClass(state, classId);
  if (record === null) {
    return "ERR NOT_FOUND";
  }
  const students = bookedCount(record);
  if (students === 0) {
    return "ERR EMPTY";
  }
  const instructor = findInstructor(state, record.instructorId);
  if (instructor === null) {
    return "ERR NOT_FOUND";
  }
  const gross = record.price * students;
  const payroll = instructor.rate * Math.floor((students + 4) / 5);
  const rawQuality = 60 + Math.floor(instructor.skill / 2) -
    students * 2 - Math.floor(record.price / 500);
  const quality = clamp(rawQuality, 0, 100);
  pushHistory(state, "RUN " + classId);
  const net = gross - payroll;
  state.cash += net;
  state.payroll += payroll;
  record.bookings = [];
  record.sessions += 1;
  record.revenue += gross;
  record.students += students;
  record.qualitySum += quality;
  instructor.sessions += 1;
  instructor.revenue += gross;
  instructor.qualitySum += quality;
  return "OK RAN " + classId + " n=" + String(students) + " gross=" + String(gross) +
    " payroll=" + String(payroll) + " net=" + String(net) + " quality=" + String(quality);
}

module.exports = { hire, openClass, book, runClass };
