#ifndef TEXTTOOLS_H
#define TEXTTOOLS_H

#include <string>
#include <vector>
using namespace std;

string cleanWord(string rawWord);

vector<string> splitIntoWords(string text);

vector<string> loadCorpus(string filename);

string getLastWord(string prompt);

string joinWords(vector<string> words);

string addTxtIfMissing(string filename);

bool saveToFile(string filename, string text);

void printInRows(vector<string> words, int perRow);

#endif
