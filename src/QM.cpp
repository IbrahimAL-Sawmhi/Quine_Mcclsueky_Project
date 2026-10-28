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
    for(size_t i =0; i < str1.length(); i++)
    {
        if(str1[i] != str2[i])
        {
            countDiffer++;
            combinedStr[i] = '-'; // the result is 010-
        }
    }

    return (countDiffer == 1);
}

vector<Term> generatePrimeImplicants(const vector<int>& minterms, const vector<int>& dontCares, int numVars) {
    vector<Term> currentTerms;
    vector<Term> primeImplicants;

    // Combine minterms and don't-care terms into one list.
    vector<int> allInputs = minterms;
    allInputs.insert(allInputs.end(), dontCares.begin(), dontCares.end());

    // Convert each input into a binary term.
    for (int val : allInputs) {
        Term newTerm;
        newTerm.bit_string = intToBinary(val, numVars);
        newTerm.covered_terms.insert(val);
        newTerm.combined = false;
        currentTerms.push_back(newTerm);
    }

    bool keepsCombining = true;

    // Keep combining terms until no more combinations are possible.
    while (keepsCombining) {
        keepsCombining = false;
        vector<Term> nextTerms;
        set<string> addedBitStrings;

        // Compare each pair to see if they differ by one bit.
        for (size_t i = 0; i < currentTerms.size(); ++i) {
            for (size_t j = i + 1; j < currentTerms.size(); ++j) {
                string mergedBitString;

                if (adjDifferenceOne(currentTerms[i].bit_string,
                                   currentTerms[j].bit_string, mergedBitString)) {

                    // Mark both terms because they have been combined.
                    currentTerms[i].combined = true;
                    currentTerms[j].combined = true;
                    keepsCombining = true;

                    // Avoid adding the same binary term more than once.
                    if (addedBitStrings.find(mergedBitString) == addedBitStrings.end()) {
                        Term newTerm;
                        newTerm.bit_string = mergedBitString;

                        // Merge the terms covered by both parent terms.
                        newTerm.covered_terms = currentTerms[i].covered_terms;
                        newTerm.covered_terms.insert(
                            currentTerms[j].covered_terms.begin(),
                            currentTerms[j].covered_terms.end()
                        );

                        newTerm.combined = false;
                        nextTerms.push_back(newTerm);
                        addedBitStrings.insert(mergedBitString);
                    }
                }
            }
        }

        // Any term that was not combined is a prime implicant.
        for (const auto& term : currentTerms) {
            if (!term.combined) {
                primeImplicants.push_back(term);
            }
        }

        // Move to the next level of terms.
        currentTerms = nextTerms;
    }

    return primeImplicants;
}

vector<Term> EssentialPI (const vector <Term>& primeImplicants, const vector<int>& minterms, vector<int>& uncoveredMins) 
{
    vector<Term> ePI;
    set<size_t> choosenEpiIndex;

    // checking which prime implicatns cover each minter.

    for( int m : minterms)
    {
        vector<size_t> coverPiIndices;

        for(size_t i = 0; i < primeImplicants.size(); i++)
        {
                if(find(primeImplicants[i].covered_terms.begin(), primeImplicants[i].covered_terms.end(), m) != primeImplicants[i].covered_terms.end())
                {
                    coverPiIndices.push_back(i);
                }
        }

        // if only one PI covers the minter, it is essential
        if(coverPiIndices.size() == 1)
        {
            size_t index = coverPiIndices[0];

            // here to avoid adding the same essential pi twice
            if (choosenEpiIndex.find(index) == choosenEpiIndex.end())
            {
                choosenEpiIndex.insert(index);
                ePI.push_back(primeImplicants[index]);
            }
        }
    }

    set<int> coveredMins;

    // collect all the minterms covered by teh essential prime implicants.

    for(const auto& term : ePI)
    {
        for(int m : term.covered_terms)
        {
            coveredMins.insert(m);
        }
    }

    // We will find the minterms that are stilluncovered

    uncoveredMins.clear();

    for(int m: minterms)
    {
        if(coveredMins.find(m) == coveredMins.end())
        {
            uncoveredMins.push_back(m);
        }
    }

    return ePI;
};

// converts binary or dash strings into a Boolean expression
string termToBooleanExpression(const string& bits)
{
    string expr = "";
    int numVars = bits.length();
    bool firstTerm = true;

    for (int i = 0; i < numVars; i++) {
        if (bits[i] != '-') {
            char varName = 'A' + i;
            if (!firstTerm) {
                expr += " ";
            }
            expr += varName;
            if (bits[i] == '0') {
                expr += "'";
            }
            firstTerm = false;
        }
    }
    return expr.empty() ? "1" : expr;
}

// finds all the uncovered elements and returns the final minimized version
string getMinimizedExpression(const vector<Term>& primeImplicants, const vector<Term>& ePI, const vector<int>& uncoveredMins)
{
    vector<Term> finalTerms = ePI;
    
    vector<int> remainingMins = uncoveredMins;

    // pick remaining prime implicants that cover the highest number of uncovered minterms
    while (!remainingMins.empty()) {
        Term bestPI;
        int maxCovered = -1;

        for (const auto& pi : primeImplicants) {
            int currentCoveredCount = 0;
            for (int m : pi.covered_terms) {
                if (find(remainingMins.begin(), remainingMins.end(), m) != remainingMins.end()) {
                    currentCoveredCount++;
                }
            }

            if (currentCoveredCount > maxCovered) {
                maxCovered = currentCoveredCount;
                bestPI = pi;
            }
        }

        // break to prevent infinite loops if the minterms can't be covered by the prime implicants
        if (maxCovered <= 0) break;

        finalTerms.push_back(bestPI);

        vector<int> stillRemaining;
        for (int m : remainingMins) {
            if (bestPI.covered_terms.find(m) == bestPI.covered_terms.end()) {
                stillRemaining.push_back(m);
            }
        }
        remainingMins = stillRemaining;
    }

    // combine all terms into a final sum of products expression
    string finalExpression = "";
    for (size_t i = 0; i < finalTerms.size(); i++) {
        finalExpression += termToBooleanExpression(finalTerms[i].bit_string);
        if (i < finalTerms.size() - 1) {
            finalExpression += " + ";
        }
    }

    return finalExpression.empty() ? "0" : finalExpression;
}
