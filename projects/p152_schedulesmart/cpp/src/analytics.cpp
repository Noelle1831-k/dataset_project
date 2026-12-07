#include "app.hpp"

int medianOf(const std::vector<int> &values) {
    int size = (int)values.size();
    if (size == 0) {
        return 0;
    }
    int middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int daysRequired(int total) {
    return (total + DAY_CAPACITY - 1) / DAY_CAPACITY;
}

std::vector<std::string> statsLines(const std::vector<Task> &items) {
    std::vector<std::string> lines;
    int count = (int)items.size();
    if (count == 0) {
        lines.push_back("STATS 0 0 0 0");
        lines.push_back("PRIO 0 0 0 0 0");
        lines.push_back("CAP 0 none 0");
        lines.push_back("LOAD 0 0");
        return lines;
    }
    int total = sumDurations(items);
    int mean = total / count;
    int median = medianOf(sortedDurations(items));
    int counts[5];
    priorityCounts(items, counts);
    int days = daysRequired(total);
    LoadInfo load = classifyLoad(items);
    Tightest tight = tightestSlack(items);
    lines.push_back("STATS " + std::to_string(count) + " " + std::to_string(total) + " " +
                    std::to_string(mean) + " " + std::to_string(median));
    lines.push_back("PRIO " + std::to_string(counts[0]) + " " + std::to_string(counts[1]) + " " +
                    std::to_string(counts[2]) + " " + std::to_string(counts[3]) + " " +
                    std::to_string(counts[4]));
    lines.push_back("CAP " + std::to_string(days) + " " + tight.id + " " + std::to_string(tight.slack));
    lines.push_back("LOAD " + std::to_string(load.heavy) + " " + std::to_string(load.urgent));
    return lines;
}
