#include "app.hpp"

static const std::vector<std::string> DESTINATIONS = {"LOCAL", "EXTERNAL", "CLOUD"};
static const std::vector<std::string> FREQUENCIES = {"DAILY", "WEEKLY", "MONTHLY"};
static const std::vector<std::string> UPDATE_FIELDS = {"NAME", "DEST", "FREQ",
                                                      "PRIORITY", "SIZE"};

std::string addJob(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR SYNTAX";
    }
    int id;
    int priority;
    int size;
    std::string name;
    std::string dest;
    std::string freq;
    std::string err;
    if (!parseIntToken(args[0], 1, 1000000, id, err)) {
        return err;
    }
    if (!parseName(args[1], name, err)) {
        return err;
    }
    if (!parseEnum(args[2], DESTINATIONS, dest, err)) {
        return err;
    }
    if (!parseEnum(args[3], FREQUENCIES, freq, err)) {
        return err;
    }
    if (!parseIntToken(args[4], 1, 5, priority, err)) {
        return err;
    }
    if (!parseIntToken(args[5], 0, 1000000, size, err)) {
        return err;
    }
    if (store.find(id) != nullptr) {
        return "ERR DUPLICATE";
    }
    store.jobs[id] = Job(id, name, dest, freq, priority, size);
    return "";
}

std::string updateJob(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    int id;
    std::string err;
    if (!parseIntToken(args[0], 1, 1000000, id, err)) {
        return err;
    }
    Job *job = store.find(id);
    if (job == nullptr) {
        return "ERR NOT_FOUND";
    }
    std::string field = upperCopy(args[1]);
    if (std::find(UPDATE_FIELDS.begin(), UPDATE_FIELDS.end(), field) ==
        UPDATE_FIELDS.end()) {
        return "ERR RANGE";
    }
    std::string parsed;
    int number = 0;
    if (field == "NAME") {
        if (!parseName(args[2], parsed, err)) {
            return err;
        }
        job->name = parsed;
    } else if (field == "DEST") {
        if (!parseEnum(args[2], DESTINATIONS, parsed, err)) {
            return err;
        }
        job->dest = parsed;
    } else if (field == "FREQ") {
        if (!parseEnum(args[2], FREQUENCIES, parsed, err)) {
            return err;
        }
        job->freq = parsed;
    } else if (field == "PRIORITY") {
        if (!parseIntToken(args[2], 1, 5, number, err)) {
            return err;
        }
        job->priority = number;
    } else {
        if (!parseIntToken(args[2], 0, 1000000, number, err)) {
            return err;
        }
        job->size = number;
    }
    return "";
}

std::string deleteJob(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    int id;
    std::string err;
    if (!parseIntToken(args[0], 1, 1000000, id, err)) {
        return err;
    }
    if (!store.remove(id)) {
        return "ERR NOT_FOUND";
    }
    return "";
}

std::string toggleJob(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    int id;
    std::string err;
    if (!parseIntToken(args[0], 1, 1000000, id, err)) {
        return err;
    }
    Job *job = store.find(id);
    if (job == nullptr) {
        return "ERR NOT_FOUND";
    }
    job->enabled = job->enabled == 1 ? 0 : 1;
    return "";
}

std::vector<Job> planJobs(Store &store, int day, int capacity, int &used) {
    std::vector<Job> selected = dueJobs(store, day);
    std::vector<Job> runs;
    used = 0;
    for (std::size_t i = 0; i < selected.size(); i += 1) {
        Job job = selected[i];
        if (job.size > capacity - used) {
            continue;
        }
        Job *stored = store.find(job.id);
        if (stored != nullptr) {
            stored->last_day = day;
        }
        job.last_day = day;
        used += job.size;
        runs.push_back(job);
    }
    return runs;
}
