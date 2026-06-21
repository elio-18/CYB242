#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
/********************************************************************
Author: Student Name 1
Purpose:
Load all dictionary words into a vector.
********************************************************************/
vector<string> loadDictionary(const string& dictionaryFile)
{
    vector<string> words;
    ifstream input(dictionaryFile);
    string word;
    while (input >> word)
    {
        words.push_back(word);
    }
    return words;
}
/********************************************************************
Author: Student Name 2
Purpose:
Determine whether a word exists in dictionary.
********************************************************************/
bool wordExists(const vector<string>& words,
                const string& target)
{
    return find(words.begin(),
                words.end(),
                target) != words.end();
}
/********************************************************************
Author: Student Name 3
Purpose:
Check spelling of words in file.
********************************************************************/
void spellCheck(const string& filename,
                const vector<string>& dictionary)
{
    ifstream input(filename);

    string word;
    cout << "\nMisspelled Words\n";
    cout << "----------------\n";
    while (input >> word)
    {
        if (!wordExists(dictionary, word))
        {
            cout << word << endl;
        }
    }
}
int main()
{
    string dictionaryFile;
    string textFile;

    cout << "Enter dictionary file: ";
    cin >> dictionaryFile;

    cout << "Enter file to check: ";
    cin >> textFile;

    vector<string> dictionary =
        loadDictionary(dictionaryFile);

    spellCheck(textFile, dictionary);
    return 0;
}


