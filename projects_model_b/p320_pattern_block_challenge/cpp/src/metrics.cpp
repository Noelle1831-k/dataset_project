#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

int scaledMean(const vector<Block>& blocks) {
    if (blocks.empty()) return 0;
    int total = 0;
    for (const auto& block : blocks) total += block.area;
    return total * 100 / static_cast<int>(blocks.size());
}

int scaledMedian(const vector<Block>& blocks) {
    if (blocks.empty()) return 0;
    vector<int> values;
    for (const auto& block : blocks) values.push_back(block.area);
    sort(values.begin(), values.end());
    int middle = static_cast<int>(values.size()) / 2;
    if (values.size() % 2 == 1) return values[static_cast<size_t>(middle)] * 100;
    return (values[static_cast<size_t>(middle - 1)] + values[static_cast<size_t>(middle)]) * 50;
}

int countOutliers(const vector<Block>& blocks, int meanScaled) {
    int total = 0;
    for (const auto& block : blocks) {
        if (block.area * 100 > 2 * meanScaled) total++;
    }
    return total;
}

vector<string> renderReport(const Game& game, const vector<Block>& blocks, int hint, pair<int, int> empty) {
    int target = game.rows * game.cols;
    int coverage = game.registry.coverage();
    int pct = target > 0 ? coverage * 10000 / target : 0;
    int complete = coverage == target ? 1 : 0;
    int total = 0;
    for (const auto& block : blocks) total += block.area;
    int mean = scaledMean(blocks);
    int median = scaledMedian(blocks);
    int outliers = countOutliers(blocks, mean);
    vector<string> lines;
    ostringstream head;
    head << "REPORT level=" << game.level << " rows=" << game.rows << " cols=" << game.cols
         << " target=" << target << " coverage=" << coverage << " pct_bps=" << pct
         << " complete=" << complete << " placed=" << game.registry.placedCount()
         << " removed=" << game.registry.removedCount();
    lines.push_back(head.str());
    ostringstream stat;
    stat << "STAT filtered=" << blocks.size() << " area_total=" << total
         << " mean_x100=" << mean << " median_x100=" << median << " outliers=" << outliers;
    lines.push_back(stat.str());
    if (hint != 0) {
        if (empty.first < 0) lines.push_back("HINT complete=1");
        else {
            ostringstream hintLine;
            hintLine << "HINT row=" << empty.first << " col=" << empty.second << " kind=tri rot=0";
            lines.push_back(hintLine.str());
        }
    }
    for (const auto& block : blocks) {
        ostringstream row;
        row << "BLOCK id=" << block.id << " kind=" << block.kind << " status=" << block.status
            << " rot=" << block.rot << " row=" << block.row << " col=" << block.col
            << " area=" << block.area;
        lines.push_back(row.str());
    }
    return lines;
}

} // namespace engine
