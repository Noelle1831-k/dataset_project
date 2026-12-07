#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

struct Car {
    int cid;
    std::string name;
    int grip;
    int power;
    int damage;
    int runs;
    long long best;
    Car();
    Car(int id, const std::string &label, int g, int p);
};

struct World {
    bool inited;
    int base;
    int segments;
    long long runs;
    std::vector<Car> cars;
    World();
    void reset(int b, int s);
    Car *find(int cid);
    const Car *find(int cid) const;
    Car *add(int cid, const std::string &name, int grip, int power);
    std::vector<int> ids() const;
    int count() const;
    int damaged_count() const;
};

struct History {
    std::vector<World> items;
    void clear();
    void push(const World &w);
    size_t depth() const;
    bool rollback(World &w, int k);
};

struct RunResult {
    long long score;
    long long best;
    int damage;
    long long combo;
    int links;
};

struct Stats {
    int cars;
    long long runs;
    long long total;
    long long mean;
    long long median;
    long long peak;
    int damaged;
};

std::vector<std::string> tokenize(const std::string &line);
bool to_int(const std::string &tok, long long &out);
bool in_range(long long value, long long lo, long long hi);
bool is_name(const std::string &tok);
long long tdiv(long long num, long long den);

RunResult simulate_run(World &w, Car &car, int speed, int entry, int drift);
void apply_upgrade(Car &car, int grip_delta, int power_delta);

std::vector<const Car *> ranked_cars(const World &w);
std::vector<const Car *> top_best(const World &w, int limit);
const Car *leader(const World &w);

std::string car_line(const Car &car);
std::vector<std::string> listing(const World &w, int limit);
std::vector<std::string> matching(const World &w, long long min_best);
bool lookup_line(const World &w, int cid, std::string &out);

long long median_of(std::vector<long long> values);
Stats build_stats(const World &w);
std::string stats_line(const Stats &s);
