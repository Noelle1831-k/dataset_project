#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Job {
    int id;
    std::string name;
    std::string dest;
    std::string freq;
    int priority;
    int size;
    int enabled;
    int last_day;
    Job();
    Job(int job_id, const std::string &job_name, const std::string &job_dest,
        const std::string &job_freq, int job_priority, int job_size);
    Job copy() const;
};

struct Store {
    std::map<int, Job> jobs;
    Job *find(int job_id);
    bool remove(int job_id);
    std::vector<Job> ordered() const;
    Store clone() const;
};

struct History {
    std::vector<Store> stack;
    void record(const Store &store);
    bool undo(Store &out);
    bool canUndo() const;
    std::size_t depth() const;
};

struct Stats {
    int count;
    int enabled;
    int total_size;
    int average;
    int local;
    int external;
    int cloud;
};

bool parseLine(const std::string &line, std::string &cmd,
               std::vector<std::string> &args);
bool parseIntToken(const std::string &text, int low, int high,
                   int &value, std::string &err);
bool parseEnum(const std::string &text, const std::vector<std::string> &allowed,
               std::string &value, std::string &err);
bool parseName(const std::string &text, std::string &value, std::string &err);
std::string upperCopy(const std::string &text);

std::string addJob(Store &store, const std::vector<std::string> &args);
std::string updateJob(Store &store, const std::vector<std::string> &args);
std::string deleteJob(Store &store, const std::vector<std::string> &args);
std::string toggleJob(Store &store, const std::vector<std::string> &args);
std::vector<Job> planJobs(Store &store, int day, int capacity, int &used);

bool filterJobs(const Store &store, const std::vector<std::string> &args,
                std::vector<Job> &out, std::string &err);
std::vector<std::string> renderJobs(const std::vector<Job> &jobs);

bool rankJobs(const Store &store, const std::string &raw,
              std::vector<Job> &out, std::string &err);
std::vector<std::string> renderRanked(const std::vector<Job> &jobs);
bool isDue(const Job &job, int day);
std::vector<Job> dueJobs(const Store &store, int day);

Stats computeStats(const Store &store);
std::string renderStats(const Stats &stats);

#endif
