#include <iostream>
#include <fstream>
#include <cctype>
#include "TextTools.h"
using namespace std;

// Lowercases letters, drops punctuation/digits, and trims leading or trailing apostrophes
// AI citation: Claude (Anthropic) helped me with trimming the apostrophes in this function (12/20/2026)
string cleanWord(string rawWord) {
    string result = "";
    int i;

    for (i = 0; i < (int)rawWord.length(); i++) {
        char letter = rawWord.at(i);
        if (isalpha(letter)) {
            result = result + (char)tolower(letter);
        } else if (letter == '\'') {
            result = result + letter;
        }
    }

    int startPos = 0;
    int endPos = (int)result.length();
    while (startPos < endPos && result.at(startPos) == '\'') {
        startPos++;
    }
    while (endPos > startPos && result.at(endPos - 1) == '\'') {
        endPos--;
    }
    return result.substr(startPos, endPos - startPos);
}

// Splits input text on whitespace and returns only non-empty cleaned words
vector<string> splitIntoWords(string text) {
    vector<string> words;
    string current = "";
    int i;

    for (i = 0; i < (int)text.length(); i++) {
        if (isspace(text.at(i))) {
            if (current != "") {
                string cleaned = cleanWord(current);
                if (cleaned != "") {
                    words.push_back(cleaned);
                }
                current = "";
            }
        } else {
            current = current + text.at(i);
        }
    }

    if (current != "") {
        string cleaned = cleanWord(current);
        if (cleaned != "") {
            words.push_back(cleaned);
        }
    }
    return words;
}

vector<string> loadCorpus(string filename) {
    vector<string> words;
    ifstream inFile;
    string rawWord;

    inFile.open(filename);
    if (!inFile.is_open()) {
        cout << "Could not open " << filename << endl;
        return words;
    }

    while (inFile >> rawWord) {
        string cleaned = cleanWord(rawWord);
        if (cleaned != "") {
            words.push_back(cleaned);
        }
    }
    inFile.close();
    return words;
}

string getLastWord(string prompt) {
    vector<string> words = splitIntoWords(prompt);
    if (words.size() == 0) {
        return "";
    }
    return words.at(words.size() - 1);
}

string joinWords(vector<string> words) {
    string result = "";
    int i;
    for (i = 0; i < (int)words.size(); i++) {
        if (i > 0) {
            result = result + " ";
        }
        result = result + words.at(i);
    }
    return result;
}

string addTxtIfMissing(string filename) {
    int length = (int)filename.length();
    if (length >= 4 && filename.substr(length - 4) == ".txt") {
        return filename;
    }
    return filename + ".txt";
}

bool saveToFile(string filename, string text) {
    ofstream outFile;
    outFile.open(filename);
    if (!outFile.is_open()) {
        return false;
    }
    outFile << text << endl;
    outFile.close();
    return true;
}

void printInRows(vector<string> words, int perRow) {
    int i;
    for (i = 0; i < (int)words.size(); i++) {
        if (i % perRow == 0) {
            cout << "   ";
        }
        cout << words.at(i) << " ";
        if (i % perRow == perRow - 1 || i == (int)words.size() - 1) {
            cout << endl;
        }
    }
}
