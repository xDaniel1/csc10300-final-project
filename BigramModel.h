#ifndef BIGRAMMODEL_H
#define BIGRAMMODEL_H

#include <string>
#include <vector>
using namespace std;

class BigramModel {
public:
    BigramModel();

    void train(vector<string> words);

    void addBigram(string first, string second);

    void sortTable();

    int findFirstIndex(string word);

    bool knowsWord(string word);

    string pickNextWord(string current, double temperature);

    string randomWord();

    vector<string> generateWords(string startWord, int howMany, double temperature);

    void printTopChoices(string word, int howMany);

    int getBigramCount();
    int getTotalWords();

private:
    int tableSize();
    bool comesAfter(int a, int b);
    void swapRows(int a, int b);

    vector<string> firstWords;
    vector<string> secondWords;
    vector<int> counts;

    int totalWords;
};

#endif
