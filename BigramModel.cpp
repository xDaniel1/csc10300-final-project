#include <iostream>
#include <cstdlib>
#include "BigramModel.h"
using namespace std;

BigramModel::BigramModel() {
    totalWords = 0;
}

int BigramModel::tableSize() {
    return (int)counts.size();
}

void BigramModel::train(vector<string> words) {
    int i;
    totalWords = (int)words.size();

    for (i = 0; i < totalWords - 1; i++) {
        addBigram(words.at(i), words.at(i + 1));
    }

    sortTable();
}

void BigramModel::addBigram(string first, string second) {
    int i;
    for (i = 0; i < tableSize(); i++) {
        if (firstWords.at(i) == first && secondWords.at(i) == second) {
            counts.at(i) = counts.at(i) + 1;
            return;
        }
    }

    firstWords.push_back(first);
    secondWords.push_back(second);
    counts.push_back(1);
}

bool BigramModel::comesAfter(int a, int b) {
    if (firstWords.at(a) > firstWords.at(b)) {
        return true;
    } else if (firstWords.at(a) < firstWords.at(b)) {
        return false;
    } else {
        return secondWords.at(a) > secondWords.at(b);
    }
}

void BigramModel::swapRows(int a, int b) {
    string tempWord = firstWords.at(a);
    firstWords.at(a) = firstWords.at(b);
    firstWords.at(b) = tempWord;

    tempWord = secondWords.at(a);
    secondWords.at(a) = secondWords.at(b);
    secondWords.at(b) = tempWord;

    int tempCount = counts.at(a);
    counts.at(a) = counts.at(b);
    counts.at(b) = tempCount;
}

// Insertion sort across the three parallel vectors by (firstWord, secondWord)
void BigramModel::sortTable() {
    int i;
    int j;
    for (i = 1; i < tableSize(); i++) {
        j = i;
        while (j > 0 && comesAfter(j - 1, j)) {
            swapRows(j - 1, j);
            j = j - 1;
        }
    }
}

// Binary search for word in sorted firstWords, then walk left to the first matching row
// AI citation: Claude (Anthropic) helped me with the binary search in this function (12/20/2026)
int BigramModel::findFirstIndex(string word) {
    int low = 0;
    int high = tableSize() - 1;
    int found = -1;
    int middle;

    while (low <= high && found == -1) {
        middle = (low + high) / 2;
        if (firstWords.at(middle) == word) {
            found = middle;
        } else if (word < firstWords.at(middle)) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    }

    while (found > 0 && firstWords.at(found - 1) == word) {
        found = found - 1;
    }
    return found;
}

bool BigramModel::knowsWord(string word) {
    return findFirstIndex(word) != -1;
}

string BigramModel::randomWord() {
    if (tableSize() == 0) {
        return "";
    }
    int index = rand() % tableSize();
    return firstWords.at(index);
}

// Scores each candidate following word using its frequency and temperature-scaled randomness
// AI citation: Claude (Anthropic) helped me figure out the temperature scoring in this function (12/20/2026)
string BigramModel::pickNextWord(string current, double temperature) {
    int start = findFirstIndex(current);

    if (start == -1) {
        return randomWord();
    }

    int bestIndex = start;
    double bestScore = -1.0;
    int i = start;

    while (i < tableSize() && firstWords.at(i) == current) {
        double fluctuation = (rand() % 1001) / 1000.0;
        double factor = (1.0 - temperature) + (temperature * fluctuation);
        double score = counts.at(i) * factor;

        if (score > bestScore) {
            bestScore = score;
            bestIndex = i;
        }
        i++;
    }
    return secondWords.at(bestIndex);
}

vector<string> BigramModel::generateWords(string startWord, int howMany, double temperature) {
    vector<string> result;
    string current = startWord;
    int i;

    for (i = 0; i < howMany; i++) {
        string next = pickNextWord(current, temperature);
        result.push_back(next);
        current = next;
    }
    return result;
}

// Displays the top howMany most frequent words after word without reordering the table
void BigramModel::printTopChoices(string word, int howMany) {
    int start = findFirstIndex(word);
    if (start == -1) {
        return;
    }

    int end = start;
    while (end < tableSize() && firstWords.at(end) == word) {
        end++;
    }

    vector<int> shown(tableSize(), 0);
    int round;
    int i;

    cout << "Most common words after \"" << word << "\":" << endl;
    for (round = 0; round < howMany; round++) {
        int bestIndex = -1;
        for (i = start; i < end; i++) {
            if (shown.at(i) == 0 && (bestIndex == -1 || counts.at(i) > counts.at(bestIndex))) {
                bestIndex = i;
            }
        }
        if (bestIndex == -1) {
            return;
        }
        shown.at(bestIndex) = 1;
        cout << "   " << secondWords.at(bestIndex) << " (seen " << counts.at(bestIndex) << "x)" << endl;
    }
}

int BigramModel::getBigramCount() {
    return tableSize();
}

int BigramModel::getTotalWords() {
    return totalWords;
}
