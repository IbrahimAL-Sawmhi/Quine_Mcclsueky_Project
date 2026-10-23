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

bool checkNums(const vector<int>& numbers, int n, string& error) {

    int limit = 1 << n;

    set<int> s;

    int i = 0;
    while (i < numbers.size())
    {
        if(!s.insert(numbers.at(i)).second) {
            error = "\nDuplicate Numbers: ";
            return false;
        }
        if (numbers.at(i) < 0 || numbers.at(i) >= limit)
        {
            error = "Number greater than limit.\n";
            return false;
        }

        i++;

    }
    return true;

}

bool parseFileInput(ifstream& file, int& var_num, string& minterms_line, string& dc_line) {

    string line; 

    if (!file.is_open()) return false;
    
        getline(file, line);
        int n = stoi(line);
        getline(file, minterms_line);
        getline(file, dc_line);


}

bool validateNoOverlap(const vector<int>& minterms, const vector<int>& dc, string& error) {

    set<int> s;

    for (int i = 0; i < minterms.size(); i++)
    {
        s.insert(minterms.at(i));
    }

    for (int i = 0; i < dc.size(); i++)
    {
        if(!(s.insert(dc.at(i)).second))
        {
            error = "Minterms and Dont Cares Overlap.\n";
            return false;
        }
        
    }

    return true;
    
}


bool parseLine(char& min_or_max, const string& line, vector<int>& numbers) {
    stringstream ss(line);
    string token;
    bool first = true;                 // this determines whether the first term is a minterm or a maxterm

    while (getline(ss, token, ','))
    {

        if (token.empty())
            return false;

        char c = token[0];          // c has either 'm' or M' 

        if (first)
        {
            min_or_max = c;         // first loop determines whether the line has minterms or maxterms
            first = false;
        }
        else if (c != min_or_max)
            return false;

        numbers.push_back(stoi(token.substr(1)));       // take the number after the type ie. "m4" and add it to the array of numbers
    }



    return true;

}

