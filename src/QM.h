#pragma once

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <set>
#include "parser.h"

using namespace std;

// This is for converting an integer into an n-bit binary string like 5 = "0101"
string intToBinary (int num, int numVars);
<<<<<<< HEAD
=======
string termToBooleanExpression(const string& bits);
string getMinimizedExpression(const vector<Term>& primeImplicants, const vector<Term>& ePI, const vector<int>& uncoveredMins);
string convertToNand(const string& minimizedExpr);
>>>>>>> 21f40cd403d97aaa4a3465da153de266c2b9dddb

//Here we will caclulate how many ones we have in the string
int countAllOnes (const string& bitStr);

// This function will check if the two bit strings differe by exaclty 1 bit position 
bool adjDifferenceOne (const string& str1, const string& str2, string& combinedStr);

vector<Term> generatePrimeImplicants( const vector<int>& minterms,const vector<int>& dontCares, int numVars);

vector<Term> EssentialPI (const vector <Term>& primeImplicants, const vector<int>& minterms, vector<int>& uncoveredMins);

string termToBooleanExpression(const string& bits);

string getMinimizedExpression(const vector<Term>& primeImplicants, const vector<Term>& ePI, const vector<int>& uncoveredMins);