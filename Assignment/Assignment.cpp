/*exp-2
w=60
create a program to identify valid tokens from the following statements
statement 1 - cout<<a+b%60*2.75;  //"if cout" is not acceptable 
*/
#include <iostream>
#include <fstream>
using namespace std;

void printIfNotPrinted(string tokenText, string tokenType, ofstream& output, string printedTokens[], int& printedCount) 
{
    for (int i = 0; i < printedCount; i++) 
    {
        if (printedTokens[i] == tokenText) 
        {
            return;
        }
    }

    cout << "\t" << tokenText << " - " << tokenType << endl;
    output << "\t" << tokenText << " - " << tokenType << endl;

    printedTokens[printedCount] = tokenText;
    printedCount++;
}

bool isConstant(char text[]) 
{
    int n = 0;
    while (text[n] != '\0') 
    {
        n++;
    }
    if (n == 0) 
    {
        return false;
    }
    bool numeric = true;
    int dotCount = 0;
    for (int i = 0; i < n; i++) {
        int asciiVal = text[i];
        if (asciiVal == 46) 
        {
            dotCount++;
            if (dotCount > 1) 
            {
                numeric = false;
                break;
            }
        }
        else if (asciiVal < 48 || asciiVal > 57) 
        {
            numeric = false;
            break;
        }
    }
    return numeric;
}

void IdentifyTokens(string input, ofstream& output, string printedTokens[], int& printedCount)
{
    string keywords[] = {"cout", "cin", "int", "float", "double", "string", "class", "return", "if","main", "else", "while", "for", "char", "switch", "case", "break", "stack", "continue", "do", "void", "public", "private", "protected", "new", "delete", "this", "namespace", "using", "try", "catch", "throw"};
    int numKeywords = sizeof(keywords) / sizeof(keywords[0]);

    string operators[] = {"+", "-", "*", "/", "%", "=", "<<", ">>", "^"};
    int numOperators = sizeof(operators) / sizeof(operators[0]);

    string Punctuations[] = {";", ",", "(", ")", "{", "}", "[", "]", ".", ":", "?", "!", "@", "#", "$", "&", "_", "~", "`", "'", "\"", "\\", "|"};
    int numPunctuations = sizeof(Punctuations) / sizeof(Punctuations[0]);

    char tempWord[100]; 
    int count = 0;

    input += " "; 

    for (int i = 0; i < input.length(); i++)
    {
        char c = input[i];

        if (c == '"') 
        {
            printIfNotPrinted("\"", "Punctuation", output, printedTokens, printedCount);
            
            string strConst = "";
            i++;

            while (i < input.length() && input[i] != '"') 
            {
                if (input[i] == ' ') { 
                    i++; 
                    continue; 
                }
                strConst += input[i];
                i++;
            }
 
            if (strConst.length() > 0)
            {
                printIfNotPrinted(strConst, "Constant", output, printedTokens, printedCount);
            }

            if (i < input.length() && input[i] == '"') 
            {
                printIfNotPrinted("\"", "Punctuation", output, printedTokens, printedCount);
            }
            
            continue; 
        }

        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '.')
        {
            tempWord[count] = c;
            count++;
        }
        else
        {
            if (count > 0)
            {
                tempWord[count] = '\0'; 
                string currentWord = tempWord;

                bool isKeyword = false;
                
                for (int k = 0; k < numKeywords; k++) {
                    if (keywords[k] == tempWord) 
                    {
                        isKeyword = true;
                        break;
                    }
                }

                if (isKeyword) 
                {
                    printIfNotPrinted(currentWord, "Keyword", output, printedTokens, printedCount);
                }
                else if (isConstant(tempWord)) 
                { 
                    printIfNotPrinted(currentWord, "Constant", output, printedTokens, printedCount);
                }
                else {
                    printIfNotPrinted(currentWord, "Identifier", output, printedTokens, printedCount);
                }

                count = 0; 
            }
            
            if (c == ' ') 
            {
                continue; 
            }
            
            if (i + 1 < input.length())
            {
                if ((c == '<' && input[i+1] == '<') || (c == '>' && input[i+1] == '>'))
                {
                    string doubleOp = "";
                    doubleOp += c;
                    doubleOp += input[i+1];
                    printIfNotPrinted(doubleOp, "Operator", output, printedTokens, printedCount);
                    i++;
                    continue;
                }
            }
            
            string currentSymbol = "";
            currentSymbol += c;

            bool isOp = false;

            for (int k = 0; k < numOperators; k++) 
            {
                if (operators[k] == currentSymbol) 
                {
                    printIfNotPrinted(currentSymbol, "Operator", output, printedTokens, printedCount);
                    isOp = true;
                    break;
                }
            }
            if (!isOp) 
            {
                for (int k = 0; k < numPunctuations; k++) 
                {
                    if (Punctuations[k] == currentSymbol) 
                    {
                        printIfNotPrinted(currentSymbol, "Punctuation", output, printedTokens, printedCount);
                        break;
                    }
                }
            }
        }
    }
}

int main()
{
    string Mytext;
    ifstream Myreadfile("LabAssignment.txt");
    ofstream MyFile("LabAssignmentOutput.txt");

    string printedTokens[1000];
    int printedCount = 0;
    
    int lineNumber = 1;
    
    while (getline (Myreadfile, Mytext))
    {
        cout <<"Line " << lineNumber << ": [ " << Mytext << " ]" << endl << endl;
        MyFile <<"Line " << lineNumber << ": [ " << Mytext << " ]" << endl << endl;
    
        IdentifyTokens(Mytext, MyFile, printedTokens, printedCount);
        
        cout << endl;
        MyFile << endl;
        
        lineNumber++;
    }
    
    Myreadfile.close(); 
    MyFile.close();
    
    return 0;
}