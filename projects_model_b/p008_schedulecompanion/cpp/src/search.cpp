#include "common.hpp"

namespace engine {

bool decodeFilter(const PairSet &args, FilterSpec *spec, std::string *error) {
    if (args.has("pri_min")) {
        Decoded value = parseInt(*args.find("pri_min"), PRI_MIN, PRI_MAX, "pri_min");
        if (!value.ok) {
            *error = value.error;
            return false;
        }
        spec->hasPriMin = true;
        spec->priMin = value.value;
    }
    if (args.has("due_max")) {
        Decoded value = parseInt(*args.find("due_max"), DUE_MIN, DUE_MAX, "due_max");
        if (!value.ok) {
            *error = value.error;
            return false;
        }
        spec->hasDueMax = true;
        spec->dueMax = value.value;
    }
    if (args.has("tag")) {
        WordResult value = parseWord(*args.find("tag"), "tag", TAG_MAX);
        if (!value.ok) {
            *error = value.error;
            return false;
        }
        spec->hasTag = true;
        spec->tag = value.value;
    }
    return true;
}

bool matches(const Task &task, const FilterSpec &spec) {
    if (spec.hasPriMin && task.pri < spec.priMin) {
        return false;
    }
    if (spec.hasDueMax && task.due > spec.dueMax) {
        return false;
    }
    if (spec.hasTag && task.tag != spec.tag) {
        return false;
    }
    return true;
}

std::vector<Task> filterTasks(std::vector<Task> tasks, const FilterSpec &spec) {
    std::vector<Task> hits;
    for (const auto &task : tasks) {
        if (matches(task, spec)) {
            hits.push_back(task);
        }
    }
    std::sort(hits.begin(), hits.end(), taskLess);
    return hits;
}

std::vector<Task> topK(const std::vector<Task> &tasks, std::size_t k) {
    std::vector<Task> ranked = tasks;
    std::sort(ranked.begin(), ranked.end(), taskLess);
    if (k == 0) {
        return std::vector<Task>();
    }
    if (ranked.size() > k) {
        ranked.resize(k);
    }
    return ranked;
}

void renderFilter(const std::vector<Task> &hits, std::vector<std::string> *out) {
    out->push_back("FILTER count=" + std::to_string(hits.size()));
    for (const auto &task : hits) {
        out->push_back("TASK " + task.tid + " pri=" + std::to_string(task.pri)
                       + " dur=" + std::to_string(task.dur)
                       + " due=" + std::to_string(task.due)
                       + " tag=" + task.tag + " score=" + std::to_string(task.score()));
    }
    out->push_back("END count=" + std::to_string(hits.size()));
}

}  // namespace engine
