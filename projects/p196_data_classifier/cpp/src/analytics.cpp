#include "app.hpp"

std::vector<std::string> evaluateDataset(const Dataset &dataset) {
    std::vector<const Sample *> rows = sampleList(dataset);
    std::map<int, ClassMetric> metrics;
    std::vector<int> classes = usedClasses(dataset);
    for (std::size_t i = 0; i < classes.size(); i += 1) {
        ClassMetric metric;
        metric.label = classes[i];
        metric.support = 0;
        metric.correct = 0;
        metric.precision = 0;
        metric.meanDistance = 0;
        metrics[metric.label] = metric;
    }
    int correct = 0;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        const Sample *sample = rows[i];
        std::string excluded = sample->sampleId;
        std::vector<Neighbor> selected =
            selectNeighbors(dataset, sample->features, &excluded);
        if (selected.empty()) {
            continue;
        }
        VoteResult prediction = vote(selected);
        ClassMetric &metric = metrics[sample->label];
        metric.support += 1;
        metric.meanDistance += prediction.meanDistance;
        if (prediction.label == sample->label) {
            metric.correct += 1;
            correct += 1;
        }
    }
    int total = static_cast<int>(rows.size());
    int accuracy = total > 0 ? correct * 10000 / total : 0;
    std::vector<std::string> lines;
    lines.push_back("EVAL " + dataset.datasetId + " " + std::to_string(correct) + " " +
                    std::to_string(total) + " " + std::to_string(accuracy));
    std::vector<ClassMetric> report;
    for (std::map<int, ClassMetric>::iterator it = metrics.begin(); it != metrics.end(); ++it) {
        ClassMetric metric = it->second;
        metric.precision = metric.support > 0 ? metric.correct * 10000 / metric.support : 0;
        metric.meanDistance = metric.support > 0 ? metric.meanDistance / metric.support : 0;
        report.push_back(metric);
    }
    std::vector<ClassMetric> ranked = rankClasses(report);
    for (std::size_t i = 0; i < ranked.size(); i += 1) {
        const ClassMetric &metric = ranked[i];
        lines.push_back("CLASS " + std::to_string(metric.label) + " " +
                        std::to_string(metric.support) + " " + std::to_string(metric.correct) + " " +
                        std::to_string(metric.precision) + " " +
                        std::to_string(metric.meanDistance));
    }
    return lines;
}
