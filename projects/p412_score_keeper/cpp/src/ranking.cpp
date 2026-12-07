#include "app.hpp"

std::vector<TeamRow> buildRows(const State &state) {
    std::vector<TeamRow> rows;
    for (int side = SIDE_HOME; side <= SIDE_AWAY; side += 1) {
        TeamRow row;
        row.name = teamName(state, side);
        row.score = teamScore(state, side);
        row.events = teamEvents(state, side);
        rows.push_back(row);
    }
    return rows;
}

static bool rowComesFirst(const TeamRow &left, const TeamRow &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.events != right.events) {
        return left.events > right.events;
    }
    std::string leftName = upperText(left.name);
    std::string rightName = upperText(right.name);
    if (leftName != rightName) {
        return leftName < rightName;
    }
    return left.name < right.name;
}

std::vector<TeamRow> rankRows(std::vector<TeamRow> rows, int topK) {
    std::sort(rows.begin(), rows.end(), rowComesFirst);
    if (topK < static_cast<int>(rows.size())) {
        rows.resize(static_cast<size_t>(topK));
    }
    return rows;
}

std::vector<std::string> handleRank(State &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!state.active) {
        lines.push_back("ERR STATE");
        return lines;
    }
    if (args.size() > 1) {
        lines.push_back("ERR RANK_ARGS");
        return lines;
    }
    int topK = 2;
    if (args.size() == 1) {
        if (!parseBounded(args[0], 1, 64, topK)) {
            lines.push_back("ERR RANK_RANGE");
            return lines;
        }
    }
    std::vector<TeamRow> ordered = rankRows(buildRows(state), topK);
    lines.push_back("OK RANK n=" + std::to_string(static_cast<int>(ordered.size())));
    int position = 1;
    for (size_t index = 0; index < ordered.size(); index += 1) {
        lines.push_back("ROW " + std::to_string(position) + " " + ordered[index].name + " " +
                        std::to_string(ordered[index].score) + " " +
                        std::to_string(ordered[index].events));
        position += 1;
    }
    return lines;
}
