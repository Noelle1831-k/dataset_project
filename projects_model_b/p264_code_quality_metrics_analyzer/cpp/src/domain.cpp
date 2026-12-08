#include "common.hpp"

namespace engine {
const std::vector<std::string>& fieldNames() {
    static const std::vector<std::string> fields = {
        "complexity", "duplication", "coverage", "style"
    };
    return fields;
}

bool fieldLimits(const std::string& fieldName, i64& minimum, i64& maximum) {
    if (fieldName == "complexity") {
        minimum = 0;
        maximum = 1000;
        return true;
    }
    if (fieldName == "duplication" || fieldName == "coverage" || fieldName == "style") {
        minimum = 0;
        maximum = 10000;
        return true;
    }
    return false;
}

bool inBounds(const std::string& fieldName, i64 value) {
    i64 minimum = 0;
    i64 maximum = 0;
    return fieldLimits(fieldName, minimum, maximum) && value >= minimum && value <= maximum;
}

i64 fieldValue(const Project& project, const std::string& fieldName) {
    if (fieldName == "complexity") return project.complexity;
    if (fieldName == "duplication") return project.duplication;
    if (fieldName == "coverage") return project.coverage;
    return project.style;
}

Project withField(const Project& project, const std::string& fieldName, i64 value) {
    Project copy = project;
    if (fieldName == "complexity") copy.complexity = value;
    if (fieldName == "duplication") copy.duplication = value;
    if (fieldName == "coverage") copy.coverage = value;
    if (fieldName == "style") copy.style = value;
    return copy;
}
} // namespace engine
