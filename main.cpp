/*
 * CSc 10300 Final Project - Small Language Model
 * Corpus Citation:
 * corpus.txt uses Chapters 1-2 of "Alice's Adventures in Wonderland" by
 * Lewis Carroll, from Project Gutenberg (https://www.gutenberg.org/ebooks/11).
 */

#include <iostream>
#include <cstdlib>
#include <ctime>
#include "BigramModel.h"
#include "TextTools.h"
using namespace std;

void printBanner();
string readPrompt();
double askTemperature();
bool askYesNo(string question);
string askFileName();
void showResult(string prompt, vector<string> generated);
void offerToSave(string prompt, vector<string> generated);

int main() {
    srand(time(0));

    int wordsToGenerate = 50;

    printBanner();

    vector<string> corpusWords = loadCorpus("corpus.txt");
    if (corpusWords.size() < 2) {
        cout << "Training text is missing or too short. Run the program from the folder that holds corpus.txt." << endl;
        return 1;
    }

    BigramModel model;
    model.train(corpusWords);
    cout << "Trained on " << model.getTotalWords() << " words ("
         << model.getBigramCount() << " different word pairs)." << endl;

    // Repeatedly read a prompt and temperature, generate continuation words, and optionally save
    bool keepGoing = true;
    while (keepGoing) {
        cout << endl;
        string prompt = readPrompt();
        double temperature = askTemperature();
        string lastWord = getLastWord(prompt);

        if (model.knowsWord(lastWord)) {
            model.printTopChoices(lastWord, 5);
        } else if (lastWord == "") {
            cout << "No words were typed, so the model will begin with a random word." << endl;
        } else {
            cout << "The model has never seen \"" << lastWord << "\" start a pair, so it will begin with a random word." << endl;
        }

        vector<string> generated = model.generateWords(lastWord, wordsToGenerate, temperature);
        showResult(prompt, generated);
        offerToSave(prompt, generated);

        keepGoing = askYesNo("Try another prompt?");
    }

    cout << "Goodbye!" << endl;
    return 0;
}

void printBanner() {
    cout << "=====================================" << endl;
    cout << "  Small Language Model (bigram autocomplete)" << endl;
    cout << "  Trained on Alice's Adventures in Wonderland" << endl;
    cout << "=====================================" << endl;
}

string readPrompt() {
    string prompt;
    cout << "Type a prompt (a few words, for example: the queen was): ";
    getline(cin, prompt);
    return prompt;
}

// Prompts for an integer 0-10, recovering from invalid non-numeric input, and scales to 0.0-1.0
double askTemperature() {
    int level = -1;

    while (level < 0 || level > 10) {
        cout << "Temperature 0-10 (0 = always the most common word, 10 = most random): ";
        cin >> level;
        if (cin.fail()) {
            if (cin.eof()) {
                return 0.7;
            }
            cin.clear();
            cin.ignore(1000, '\n');
            level = -1;
        } else {
            cin.ignore(1000, '\n');
        }
    }
    return level / 10.0;
}

bool askYesNo(string question) {
    char answer = 'n';
    cout << question << " (y/n): ";
    cin >> answer;
    cin.ignore(1000, '\n');
    return answer == 'y' || answer == 'Y';
}

string askFileName() {
    string filename = "output";
    cout << "File name to save to (for example story.txt): ";
    cin >> filename;
    cin.ignore(1000, '\n');
    return addTxtIfMissing(filename);
}

void showResult(string prompt, vector<string> generated) {
    cout << endl << "Your prompt: " << prompt << endl;
    cout << "The model continues with " << generated.size() << " words:" << endl;
    printInRows(generated, 10);
    cout << endl;
}

void offerToSave(string prompt, vector<string> generated) {
    if (askYesNo("Save this output to a .txt file?")) {
        string filename = askFileName();
        string fullText = prompt + " " + joinWords(generated);
        if (saveToFile(filename, fullText)) {
            cout << "Saved to " << filename << endl;
        } else {
            cout << "Sorry, could not write " << filename << endl;
        }
    }
}
