#include "app.hpp"

std::vector<FlowItem> collect_flow(App &app, const std::string &origin,
                                   int depth) {
    std::vector<std::pair<std::string, int>> queue;
    std::set<std::string> seen;
    std::vector<FlowItem> found;
    queue.push_back(std::make_pair(origin, 0));
    seen.insert(origin);
    int head = 0;
    while (head < static_cast<int>(queue.size())) {
        std::string current = queue[head].first;
        int distance = queue[head].second;
        head += 1;
        if (distance >= depth) {
            continue;
        }
        for (const std::string &other : neighbors(app, current)) {
            if (seen.find(other) != seen.end()) {
                continue;
            }
            seen.insert(other);
            const Note *note = get_note(app, other);
            int node_degree = degree(app, other);
            FlowItem item{other, distance + 1, flow_score(*note, node_degree),
                          node_degree, note->priority};
            found.push_back(item);
            queue.push_back(std::make_pair(other, distance + 1));
        }
    }
    return found;
}

void cmd_flow(App &app, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        emit_error("SYNTAX");
        return;
    }
    const std::string &origin = args[0];
    if (!valid_id(origin)) {
        emit_error("ID");
        return;
    }
    int depth = parse_depth(args[1]);
    if (depth < 0) {
        emit_error("DEPTH");
        return;
    }
    if (!has_note(app, origin)) {
        emit_error("NO_NOTE");
        return;
    }
    std::vector<FlowItem> items = collect_flow(app, origin, depth);
    sort_flow(items);
    std::cout << "FLOW " << items.size() << "\n";
    for (const FlowItem &item : items) {
        std::cout << "NODE " << item.id << " " << item.depth << " "
                  << item.score << " " << item.degree << " "
                  << item.priority << "\n";
    }
}
