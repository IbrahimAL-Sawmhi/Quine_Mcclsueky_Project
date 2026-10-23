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

