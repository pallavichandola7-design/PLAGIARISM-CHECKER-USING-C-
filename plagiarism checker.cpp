#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <set>
using namespace std;

string toLowerCase(string str) {
    for (int i = 0; i < str.length(); i++) {
        str[i] = tolower(str[i]);
    }
    return str;
}

string cleanWord(string word) {
    string result = "";
    for (char c : word) {
        if (isalnum(c)) {
            result += c;
        }
    }
    return result;
}

vector<string> readFile(string filename) {
    ifstream file(filename);
    vector<string> words;
    string word;

    if (!file) {
        cout << "Error opening file: " << filename << endl;
        return words;
    }

    while (file >> word) {
        word = toLowerCase(word);
        word = cleanWord(word);
        words.push_back(word);
    }

    return words;
}

double calculateSimilarity(vector<string> a, vector<string> b) {
    set<string> setB(b.begin(), b.end());
    int match = 0;

    for (string word : a) {
        if (setB.find(word) != setB.end()) {
            match++;
        }
    }

    return (double)match / a.size() * 100;
}

void showMatchingWords(vector<string> a, vector<string> b) {
    set<string> setB(b.begin(), b.end());

    cout << "\nMatching words:\n";
    for (string word : a) {
        if (setB.find(word) != setB.end()) {
            cout << word << " ";
        }
    }
    cout << endl;
}

int main() {
    int choice;

    do {
        cout << "\n===== Plagiarism Checker =====\n";
        cout << "1. Compare Files\n";
        cout << "2. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            string file1, file2;

            cout << "Enter first file name: ";
            cin >> file1;

            cout << "Enter second file name: ";
            cin >> file2;

            vector<string> words1 = readFile(file1);
            vector<string> words2 = readFile(file2);

            if (words1.empty() || words2.empty()) {
                cout << "Error reading files.\n";
                continue;
            }

            double similarity = calculateSimilarity(words1, words2);

            cout << "\nSimilarity: " << similarity << "%\n";

            if (similarity >= 75) {
                cout << "High Plagiarism Detected!\n";
            }
            else if (similarity >= 40) {
                cout << "Moderate Similarity Found.\n";
            }
            else {
                cout << "Low or No Plagiarism.\n";
            }

            showMatchingWords(words1, words2);
        }

    } while (choice != 2);

    cout << "Exiting program...\n";
    return 0;
}