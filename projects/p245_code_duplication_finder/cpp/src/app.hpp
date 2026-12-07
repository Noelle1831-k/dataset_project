#ifndef CODE_DUP_APP_HPP
#define CODE_DUP_APP_HPP

#include <string>
#include <vector>

const int MAX_BLOCKS = 256;
const int MAX_HISTORY = 100;
const int MIN_TOKENS = 3;
const int MAX_TOKENS = 12;
const int TOKEN_LEN = 16;
const int FILE_LEN = 64;

struct Block {
    int id;
    std::string file;
    long long line;
    std::vector<std::string> tokens;
};

struct HistoryEntry {
    std::string kind;
    Block old;
};

struct Store {
    std::vector<Block> blocks;
    std::vector<HistoryEntry> history;
};

std::vector<std::string> splitFields(const std::string &line);
bool parseInteger(const std::string &text, long long low, long long high, long long &out);
bool validName(const std::string &text, std::size_t limit);
bool validPrefix(const std::string &text);
bool parseTokens(const std::string &raw, std::vector<std::string> &tokens);

Store newStore();
Block *findBlock(Store &store, int blockId);
bool insertBlock(Store &store, const Block &block);
bool removeBlock(Store &store, int blockId);
bool replaceBlock(Store &store, const Block &block);
std::vector<Block *> blocksById(Store &store);
Block cloneBlock(const Block &block);

std::string addBlock(Store &store, int blockId, const std::string &file, long long line,
                     const std::vector<std::string> &tokens);
std::string updateBlock(Store &store, int blockId, const std::string &file, long long line,
                        const std::vector<std::string> &tokens);
std::string deleteBlock(Store &store, int blockId);

void recordHistory(Store &store, const std::string &kind, const Block &oldBlock);
bool undo(Store &store, std::string &message);

bool matches(const Block &block, const std::string &prefix, long long minLine, long long maxLine);
std::string formatBlock(const Block &block);
std::vector<std::string> listBlocks(Store &store, const std::string &prefix,
                                    long long minLine, long long maxLine);

int lcsLength(const std::vector<std::string> &left, const std::vector<std::string> &right);
int similarity(const std::vector<std::string> &left, const std::vector<std::string> &right,
               int &lcs, int &longest);
void findPairs(Store &store, int threshold, int limit);

void statsLines(Store &store);

#endif
