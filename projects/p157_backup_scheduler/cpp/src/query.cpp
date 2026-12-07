#include "app.hpp"

static const std::vector<std::string> DESTINATIONS = {"LOCAL", "EXTERNAL", "CLOUD"};
static const std::vector<std::string> FREQUENCIES = {"DAILY", "WEEKLY", "MONTHLY"};

bool filterJobs(const Store &store, const std::vector<std::string> &args,
                std::vector<Job> &out, std::string &err) {
    if (args.empty()) {
        err = "ERR SYNTAX";
        return false;
    }
    std::string mode = upperCopy(args[0]);
    if (mode == "ALL") {
        if (args.size() != 1) {
            err = "ERR SYNTAX";
            return false;
        }
        out = store.ordered();
        return true;
    }
    if (mode != "DEST" && mode != "FREQ" && mode != "NAME" &&
        mode != "ENABLED") {
        err = "ERR SYNTAX";
        return false;
    }
    if (args.size() != 2) {
        err = "ERR SYNTAX";
        return false;
    }
    std::vector<Job> all = store.ordered();
    out.clear();
    if (mode == "DEST") {
        std::string wanted;
        if (!parseEnum(args[1], DESTINATIONS, wanted, err)) {
            return false;
        }
        for (std::size_t i = 0; i < all.size(); i += 1) {
            if (all[i].dest == wanted) {
                out.push_back(all[i]);
            }
        }
    } else if (mode == "FREQ") {
        std::string wanted;
        if (!parseEnum(args[1], FREQUENCIES, wanted, err)) {
            return false;
        }
        for (std::size_t i = 0; i < all.size(); i += 1) {
            if (all[i].freq == wanted) {
                out.push_back(all[i]);
            }
        }
    } else if (mode == "ENABLED") {
        int wanted;
        if (!parseIntToken(args[1], 0, 1, wanted, err)) {
            return false;
        }
        for (std::size_t i = 0; i < all.size(); i += 1) {
            if (all[i].enabled == wanted) {
                out.push_back(all[i]);
            }
        }
    } else {
        for (std::size_t i = 0; i < all.size(); i += 1) {
            if (all[i].name.find(args[1]) != std::string::npos) {
                out.push_back(all[i]);
            }
        }
    }
    return true;
}

std::vector<std::string> renderJobs(const std::vector<Job> &jobs) {
    std::vector<std::string> lines;
    lines.push_back("JOBS " + std::to_string(jobs.size()));
    for (std::size_t i = 0; i < jobs.size(); i += 1) {
        const Job &job = jobs[i];
        std::string line = "JOB " + std::to_string(job.id) + " " + job.name +
            " " + job.dest + " " + job.freq + " " +
            std::to_string(job.priority) + " " + std::to_string(job.size) +
            " " + std::to_string(job.enabled) + " " +
            std::to_string(job.last_day);
        lines.push_back(line);
    }
    return lines;
}
