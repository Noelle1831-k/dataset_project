#include "app.hpp"

typedef std::string (*MutationFn)(Store &, const std::vector<std::string> &);

class Engine {
public:
    Store store;
    History history;

    std::vector<std::string> attempt(MutationFn fn,
                                     const std::vector<std::string> &args,
                                     const std::string &success) {
        history.record(store);
        std::string err = fn(store, args);
        if (!err.empty()) {
            Store restored;
            if (history.undo(restored)) {
                store = restored;
            }
            return std::vector<std::string>(1, err);
        }
        return std::vector<std::string>(1, success);
    }

    std::vector<std::string> queryCommand(const std::vector<std::string> &args) {
        if (args.empty()) {
            return std::vector<std::string>(1, "ERR SYNTAX");
        }
        std::string mode = upperCopy(args[0]);
        if (mode == "RANK") {
            if (args.size() != 2) {
                return std::vector<std::string>(1, "ERR SYNTAX");
            }
            std::vector<Job> jobs;
            std::string err;
            if (!rankJobs(store, args[1], jobs, err)) {
                return std::vector<std::string>(1, err);
            }
            return renderRanked(jobs);
        }
        if (mode == "STATS") {
            if (args.size() != 1) {
                return std::vector<std::string>(1, "ERR SYNTAX");
            }
            return std::vector<std::string>(1, renderStats(computeStats(store)));
        }
        std::vector<Job> jobs;
        std::string err;
        if (!filterJobs(store, args, jobs, err)) {
            return std::vector<std::string>(1, err);
        }
        return renderJobs(jobs);
    }

    std::vector<std::string> plan(const std::vector<std::string> &args) {
        if (args.size() != 2) {
            return std::vector<std::string>(1, "ERR SYNTAX");
        }
        int day;
        int capacity;
        std::string err;
        if (!parseIntToken(args[0], 0, 100000, day, err)) {
            return std::vector<std::string>(1, err);
        }
        if (!parseIntToken(args[1], 0, 10000000, capacity, err)) {
            return std::vector<std::string>(1, err);
        }
        history.record(store);
        int used = 0;
        std::vector<Job> runs = planJobs(store, day, capacity, used);
        std::vector<std::string> lines;
        lines.push_back("PLAN " + std::to_string(runs.size()) + " " +
            std::to_string(used) + " " + std::to_string(capacity - used));
        for (std::size_t i = 0; i < runs.size(); i += 1) {
            lines.push_back("RUN " + std::to_string(runs[i].id) + " " +
                runs[i].name + " " + std::to_string(runs[i].size));
        }
        return lines;
    }

    std::vector<std::string> execute(const std::string &line, bool &stop) {
        stop = false;
        std::string cmd;
        std::vector<std::string> args;
        if (!parseLine(line, cmd, args)) {
            return std::vector<std::string>();
        }
        if (cmd == "QUIT") {
            stop = true;
            return std::vector<std::string>();
        }
        if (cmd == "ADD") {
            if (args.size() != 6) {
                return std::vector<std::string>(1, "ERR SYNTAX");
            }
            int id;
            std::string err;
            if (!parseIntToken(args[0], 1, 1000000, id, err)) {
                return std::vector<std::string>(1, err);
            }
            return attempt(addJob, args, "ADDED " + std::to_string(id));
        }
        if (cmd == "UPDATE") {
            if (args.size() != 3) {
                return std::vector<std::string>(1, "ERR SYNTAX");
            }
            int id;
            std::string err;
            if (!parseIntToken(args[0], 1, 1000000, id, err)) {
                return std::vector<std::string>(1, err);
            }
            return attempt(updateJob, args, "UPDATED " + std::to_string(id));
        }
        if (cmd == "DELETE") {
            if (args.size() != 1) {
                return std::vector<std::string>(1, "ERR SYNTAX");
            }
            int id;
            std::string err;
            if (!parseIntToken(args[0], 1, 1000000, id, err)) {
                return std::vector<std::string>(1, err);
            }
            return attempt(deleteJob, args, "DELETED " + std::to_string(id));
        }
        if (cmd == "TOGGLE") {
            if (args.size() != 1) {
                return std::vector<std::string>(1, "ERR SYNTAX");
            }
            int id;
            std::string err;
            if (!parseIntToken(args[0], 1, 1000000, id, err)) {
                return std::vector<std::string>(1, err);
            }
            std::string success = "TOGGLED " + std::to_string(id);
            std::vector<std::string> lines = attempt(toggleJob, args, success);
            if (lines[0] == success) {
                Job *job = store.find(id);
                if (job != nullptr) {
                    lines[0] += " " + std::to_string(job->enabled);
                }
            }
            return lines;
        }
        if (cmd == "UNDO") {
            if (!args.empty()) {
                return std::vector<std::string>(1, "ERR SYNTAX");
            }
            Store restored;
            if (!history.undo(restored)) {
                return std::vector<std::string>(1, "ERR NO_HISTORY");
            }
            store = restored;
            return std::vector<std::string>(1, "UNDO OK");
        }
        if (cmd == "QUERY") {
            return queryCommand(args);
        }
        if (cmd == "PLAN") {
            return plan(args);
        }
        return std::vector<std::string>(1, "ERR SYNTAX");
    }
};

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Engine engine;
    std::string line;
    while (std::getline(std::cin, line)) {
        bool stop = false;
        std::vector<std::string> lines = engine.execute(line, stop);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
