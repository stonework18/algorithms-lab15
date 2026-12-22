#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <utility>
using namespace std;
vector<int> computePrefixFunction(const string& pattern) {
    int m = pattern.length();
    vector<int> pi(m, 0);

    for (int i = 1; i < m; i++) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
} // КМП-поиск
vector<int> kmpSearch(const string & text, const string & pattern) {
    vector<int> positions;
    int n = text.length();
    int m = pattern.length();

    if (m == 0 || m > n) return positions;
    vector<int> pi = computePrefixFunction(pattern);
    int j = 0; 

    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        } if (text[i] == pattern[j]) { 
            j++;
        } if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1]; 
        }
    } return positions;
}

void studentSorting() {
    cout << "\n Часть 2. STL\n";

    int count;
    cout << "Введите кол-во студентов: "; cin >> count;

    vector<pair<string, int>> students;
    students.reserve(count);

    for (int i = 0; i < count; i++) {
        string name;
        int score;
        cout << "Студент " << i + 1 << ", Имя и балл: "; cin >> name >> score;
        students.push_back(make_pair(name, score));
    } 
    sort(students.begin(), students.end(),
        [](const pair<string, int>& a, const pair<string, int>& b) {
            if (a.second != b.second) return a.second > b.second; 
            return a.first < b.first; 
        });
    cout << "\nОтсортированный список:\n";
    cout << left << setw(15) << "Имя" << setw(10) << "Балл" << endl;
    cout << string(25, '-') << endl;
    for (const auto& student : students) {
        cout << left << setw(15) << student.first
            << setw(10) << student.second << endl;
    }
}

void printVis(const string& text, const string& pattern, const vector<int>& positions) {
    cout << text << endl;
    for (int pos : positions) {
        cout << string(pos, ' ') << pattern << "  (позиция " << pos << ")\n";
    }
}

int main() {
    string text, pattern;
    int inputChoice;

    cout << "Part 1.\n1 — from the keyboard\n";
    cout << "2 — from the file (input.txt)\n";
    cout << "Your choice: ";
    cin >> inputChoice;
    cin.ignore(); 

    if (inputChoice == 2) {
        ifstream file("input.txt");
        if (file.is_open()) {
            getline(file, text);
            file.close();
            cout << "Text from the file: " << text << endl;
        }
        else {
            cout << "Failed to open input.txt. Enter the text manually: ";
            getline(cin, text);
        }
    }
    else {
        cout << "Enter the text: ";
        getline(cin, text);
    }

    cout << "Enter a search pattern: ";
    getline(cin, pattern);

    vector<int> positions = kmpSearch(text, pattern);

    cout << "\nKMP results (overlapping search)\n";
    cout << "Text:   " << text << endl;
    cout << "Sample: " << pattern << endl;

    if (positions.empty()) {
        cout << "No entries found.\n";
    }
    else {
        cout << "Occurrences found (with overlap): " << positions.size() << endl;
        cout << "Positions: ";
        for (int pos : positions) cout << pos << " ";
        cout << endl;

        printVis(text, pattern, positions);
    }

    studentSorting();

    return 0;
}
