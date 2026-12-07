#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

const int MAX_CARS = 32;
const int MAX_HISTORY = 200;
const int MAX_STEP = 1000;
const int MAX_UNDO = 100;
const int DEFAULT_TOP = 3;
const int MAX_TOP = 32;

struct Car {
  int id;
  std::string name;
  int grip;
  int power;
  int score;
  int combo;
  std::string state;
  int drifts;
  int spins;
};

struct Snapshot {
  int tick;
  std::vector<Car> cars;
};

struct World {
  bool init;
  int tick;
  std::vector<Car> cars;
  std::vector<Snapshot> history;
  int seedGrip;
  int seedPower;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &tok, int &out);
bool inRange(int value, int lo, int hi);
bool parseWord(const std::string &tok, int maxLen, std::string &out);
bool parseId(const std::string &tok, int &out);

// store.cpp
Car makeCar(int cid, const std::string &name, int grip, int power);
World makeWorld();
void resetWorld(World &world, int grip, int power);
int findCar(const World &world, int cid);
int carCount(const World &world);
bool isFull(const World &world);
std::vector<Car> cloneCars(const std::vector<Car> &cars);

// mutations.cpp
bool validTier(int tier);
int baseGain(const Car &car, int tier, int quality);
int applyDrift(World &world, Car &car, int tier, int quality);
int advanceTick(World &world);
int stepWorld(World &world, int n);
std::string addCar(World &world, int cid, const std::string &name, int grip, int power);

// history.cpp
Snapshot snapshot(const World &world);
int record(World &world);
void restore(World &world, const Snapshot &snap);
int depth(const World &world);
std::string undo(World &world, int k);
void clearHistory(World &world);

// query.cpp
std::string formatCar(const Car &car);
int findCarIndex(const World &world, int cid);
bool queryOne(const World &world, int cid, std::string &out);
std::vector<Car> sortedById(const World &world);
std::vector<std::string> queryAll(const World &world);
std::vector<std::string> listNames(const World &world);

// ranking.cpp
std::vector<Car> ranked(const World &world);
bool carLess(const Car &a, const Car &b);
std::vector<Car> topK(const World &world, int top);
std::vector<std::string> rankLines(const World &world, int top);
bool bestCar(const World &world, Car &out);

// analytics.cpp
int totalScore(const World &world);
int maxScore(const World &world);
int minScore(const World &world);
int meanScore(const World &world);
int sumField(const World &world, const std::string &key);
int spreadScore(const World &world);
std::vector<std::string> statsLines(const World &world);

// main.cpp
std::vector<std::string> dispatch(World &world, const std::vector<std::string> &parts, bool &stop);

#endif
