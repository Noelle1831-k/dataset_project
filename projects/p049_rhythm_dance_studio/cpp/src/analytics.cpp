#include "app.hpp"
#include <algorithm>

int medianValue(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::vector<std::string> statsLines(State &state) {
    int instructors = static_cast<int>(state.instructors.size());
    int classes = static_cast<int>(state.classes.size());
    int gross = 0;
    int sessions = 0;
    int students = 0;
    int qualitySum = 0;
    int booked = 0;
    int capacity = 0;
    std::vector<int> revenues;
    for (const ClassRecord &record : state.classes) {
        gross += record.revenue;
        sessions += record.sessions;
        students += record.students;
        qualitySum += record.qualitySum;
        booked += bookedCount(record);
        capacity += record.capacity;
        revenues.push_back(record.revenue);
    }
    int average = sessions > 0 ? qualitySum / sessions : 0;
    int utilization = capacity > 0 ? booked * 10000 / capacity : 0;
    int profit = gross - state.payroll;
    std::vector<std::string> lines;
    lines.push_back("STATS cash=" + std::to_string(state.cash) + " instructors=" +
                    std::to_string(instructors) + " classes=" + std::to_string(classes) +
                    " booked=" + std::to_string(booked));
    lines.push_back("TOTALS sessions=" + std::to_string(sessions) + " students=" +
                    std::to_string(students) + " gross=" + std::to_string(gross) +
                    " payroll=" + std::to_string(state.payroll) + " profit=" +
                    std::to_string(profit));
    lines.push_back("METRICS avg_quality=" + std::to_string(average) + " median_revenue=" +
                    std::to_string(medianValue(revenues)) + " utilization=" +
                    std::to_string(utilization));
    return lines;
}
