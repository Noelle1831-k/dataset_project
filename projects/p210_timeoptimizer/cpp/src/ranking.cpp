#include "app.hpp"

namespace ranking {

bool detect_cycle(const Store &store) {
    std::size_t n = store.tasks.size();
    std::vector<int> indegree(n, 0);
    std::vector<std::vector<int> > children(n);
    for (std::size_t i = 0; i < n; i += 1) {
        const std::vector<int> &deps = store.tasks[i].deps;
        for (std::size_t j = 0; j < deps.size(); j += 1) {
            std::size_t source = store.index_of(deps[j]);
            indegree[i] += 1;
            children[source].push_back(static_cast<int>(i));
        }
    }
    std::vector<int> queue;
    for (std::size_t i = 0; i < n; i += 1) {
        if (indegree[i] == 0) {
            queue.push_back(static_cast<int>(i));
        }
    }
    std::size_t head = 0;
    std::size_t visited = 0;
    while (head < queue.size()) {
        int node = queue[head];
        head += 1;
        visited += 1;
        for (std::size_t k = 0; k < children[node].size(); k += 1) {
            int child = children[node][k];
            indegree[child] -= 1;
            if (indegree[child] == 0) {
                queue.push_back(child);
            }
        }
    }
    return visited != n;
}

bool prefer(const Task &task, const Task &incumbent) {
    if (task.prio != incumbent.prio) {
        return task.prio > incumbent.prio;
    }
    if (task.deadline != incumbent.deadline) {
        return task.deadline < incumbent.deadline;
    }
    return task.id < incumbent.id;
}

bool schedule(const Store &store, int now, std::vector<Slot> &order, int &makespan, int &late) {
    order.clear();
    if (detect_cycle(store)) {
        return false;
    }
    std::size_t n = store.tasks.size();
    std::vector<int> ends(n, -1);
    std::size_t done = 0;
    while (done < n) {
        const Task *best = 0;
        for (std::size_t i = 0; i < n; i += 1) {
            const Task &task = store.tasks[i];
            if (ends[i] >= 0) {
                continue;
            }
            bool ready = true;
            for (std::size_t j = 0; j < task.deps.size(); j += 1) {
                std::size_t dep = store.index_of(task.deps[j]);
                if (ends[dep] < 0) {
                    ready = false;
                    break;
                }
            }
            if (!ready) {
                continue;
            }
            if (best == 0 || prefer(task, *best)) {
                best = &task;
            }
        }
        if (best == 0) {
            return false;
        }
        int start = now;
        for (std::size_t j = 0; j < best->deps.size(); j += 1) {
            int finish = ends[store.index_of(best->deps[j])];
            if (finish > start) {
                start = finish;
            }
        }
        Slot slot;
        slot.id = best->id;
        slot.start = start;
        slot.end = start + best->dur;
        ends[store.index_of(best->id)] = slot.end;
        order.push_back(slot);
        done += 1;
    }
    makespan = 0;
    late = 0;
    for (std::size_t i = 0; i < order.size(); i += 1) {
        int span = order[i].end - now;
        if (span > makespan) {
            makespan = span;
        }
        const Task *task = store.find(order[i].id);
        if (task != 0 && order[i].end > task->deadline) {
            late += 1;
        }
    }
    return true;
}

bool rank_before(const Task &a, const Task &b) {
    if (a.prio != b.prio) {
        return a.prio > b.prio;
    }
    if (a.deadline != b.deadline) {
        return a.deadline < b.deadline;
    }
    return a.id < b.id;
}

std::vector<std::string> handle_rank(const Store &store, const std::vector<std::string> &raw) {
    std::vector<std::string> rows;
    if (raw.size() != 1) {
        rows.push_back("ERR SYNTAX");
        return rows;
    }
    int k = 0;
    if (!parser::parse_uint(raw[0], k) || !parser::in_range(k, 1, MAX_ID)) {
        rows.push_back("ERR ARG");
        return rows;
    }
    std::vector<Task> tasks;
    std::vector<int> ids = store.sorted_ids();
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        tasks.push_back(*store.find(ids[i]));
    }
    std::sort(tasks.begin(), tasks.end(), rank_before);
    std::size_t limit = static_cast<std::size_t>(k);
    if (limit > tasks.size()) {
        limit = tasks.size();
    }
    for (std::size_t pos = 0; pos < limit; pos += 1) {
        const Task &task = tasks[pos];
        rows.push_back("RANK " + std::to_string(pos + 1) + " " + std::to_string(task.id) + " " +
                       std::to_string(task.prio) + " " + std::to_string(task.dur) + " " +
                       std::to_string(task.deadline));
    }
    rows.push_back("RANK count=" + std::to_string(limit));
    return rows;
}

std::vector<std::string> handle_plan(const Store &store, const std::vector<std::string> &raw) {
    std::vector<std::string> rows;
    if (raw.size() != 1) {
        rows.push_back("ERR SYNTAX");
        return rows;
    }
    int now = 0;
    if (!parser::parse_uint(raw[0], now) || !parser::in_range(now, 0, 100000000)) {
        rows.push_back("ERR ARG");
        return rows;
    }
    std::vector<Slot> order;
    int makespan = 0;
    int late = 0;
    if (!schedule(store, now, order, makespan, late)) {
        rows.push_back("ERR CYCLE");
        return rows;
    }
    for (std::size_t i = 0; i < order.size(); i += 1) {
        rows.push_back("SCHED " + std::to_string(order[i].id) + " " + std::to_string(order[i].start) +
                       " " + std::to_string(order[i].end));
    }
    rows.push_back("PLAN count=" + std::to_string(order.size()) + " makespan=" +
                   std::to_string(makespan) + " late=" + std::to_string(late));
    return rows;
}

}
