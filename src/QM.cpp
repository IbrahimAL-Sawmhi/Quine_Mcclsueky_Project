#include "qm.h"
#include <iostream>
#include <algorithm>


string intToBinary (int num, int numVars)
{
    string binary = "";
    for(int i =numVars - 1; i >=0; i--)
    {

        binary += ((num >> i) & 1) ? '1' : '0'; //Here the bitwise operation work directly on the binary representaion of the decimal number
    }
    return binary;
}

int countAllOnes (const string& bitStr)
{
    int ones = 0;
    for(char c : bitStr) {
        if (c == '1') ones++;
    }


    return ones;
}

bool adjDifferenceOne(const string& str1, const string& str2, string& combinedStr)
{
    combinedStr = str1; // for example str1 = "0101" and str2 = "0100"
    int countDiffer = 0;
    for(int i =0; i < str1.length(); i++)
    {
        if(str1[i] != str2[i])
        {
            countDiffer++;
            combinedStr[i] = '-'; // the result is 010-
        }
    }

    return (countDiffer == 1);
}

vector<Term> generatePrimeImplicants(  const vector<int>& minterms,const vector<int>& dontCares,int numVars)
    {
        
    }