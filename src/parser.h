#pragma once

#include <vector>
#include <cctype>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <fstream>
#include <sstream>

using namespace std;

struct Term {
    string bit_string;
    set<int> covered_terms;
    bool combined;

    Term() : bit_string(""), combined(false) {}
    
};

bool checkNums(const vector<int>& numbers, int n, string& error);

bool parseFileInput(ifstream& file, int& var_num, string& minterms_line, string& dc_line) ;

bool validateNoOverlap(const vector<int>& minterms, const vector<int>& dc, string& error) ;

bool parseLine(char& min_or_max, const string& line, vector<int>& numbers) ;

vector<int> maxToMin(const vector<int>& maxterms, const vector<int>& dc, int n);

