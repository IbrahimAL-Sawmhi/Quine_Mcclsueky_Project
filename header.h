#include <vector>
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

bool parseInput(ifstream& file, int& var_num, string& minterms_line, string& dc_line) {

    string line; 

    if (!file.is_open()) return false;
    
        getline(file, line);
        int n = stoi(line);
        getline(file, minterms_line);
        getline(file, dc_line);


}