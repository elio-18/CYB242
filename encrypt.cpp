/********************************************************************
Assignment 5
Problem: P8.7 Random Monoalphabet Cipher
Team Members:
- Student Name 1
- Student Name 2
- Student Name 3
********************************************************************/
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;
/********************************************************************
Author: Student Name 1
Purpose:
Create cipher alphabet from keyword.
********************************************************************/
string buildCipherAlphabet(string keyword)
{
    string cipher;
    for (char letter : keyword)
    {
        letter = toupper(letter);
        if (cipher.find(letter) == string::npos)
        {
            cipher += letter;
        }
    }

    for (char letter = 'Z';
         letter >= 'A';
         letter--)
    {
        if (cipher.find(letter) == string::npos)
        {
            cipher += letter;
        }
    }
    return cipher;
}
/********************************************************************
Author: Student Name 2
Purpose:
Encrypt a single character.
********************************************************************/
char encryptCharacter(char ch,
                      const string& cipher)
{
    if (!isalpha(ch))
    {
        return ch;
    }
    bool lower = islower(ch);
    ch = toupper(ch);
    int index = ch - 'A';
    char encrypted = cipher[index];
    if (lower)
    {
        encrypted = tolower(encrypted);
    }
    return encrypted;
}
/********************************************************************
Author: Student Name 2

Purpose:
Decrypt a single character.
********************************************************************/
char decryptCharacter(char ch,
                      const string& cipher)
{
    if (!isalpha(ch))
    {
        return ch;
    }
    bool lower = islower(ch);
    ch = toupper(ch);
    int index = cipher.find(ch);
    char decrypted = 'A' + index;
    if (lower)
    {
        decrypted = tolower(decrypted);
    }
    return decrypted;
}
/********************************************************************
Author: Student Name 3
Purpose:
Process entire file.
********************************************************************/
void processFile(const string& inputFile,
                 const string& outputFile,
                 const string& cipher,
                 bool decrypt)
{
    ifstream input(inputFile);
    ofstream output(outputFile);
    char ch;
    while (input.get(ch))
    {
        if (decrypt)
        {
            output << decryptCharacter(ch,
                                       cipher);
        }
        else
        {
            output << encryptCharacter(ch,
                                       cipher);
        }
    }
}
int main(int argc, char* argv[])
{
    if (argc < 5)
    {
        cout << "Usage:\n";
        cout << "crypt -e|-d -kKEY input output\n";
        return 1;
    }
    string mode = argv[1];
    string keywordArgument = argv[2];
    if (keywordArgument.substr(0, 2) != "-k")
    {
        cout << "Error: keyword required.\n";
        return 1;
    }
    string keyword =
        keywordArgument.substr(2);
    string inputFile = argv[3];
    string outputFile = argv[4];
    string cipher =
        buildCipherAlphabet(keyword);
    bool decrypt =
        (mode == "-d");

    processFile(inputFile,
                outputFile,
                cipher,
                decrypt);
    cout << "Operation completed.\n";
    return 0;
}
