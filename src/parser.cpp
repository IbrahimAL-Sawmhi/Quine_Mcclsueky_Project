#include "parser.h"

bool checkNums(const vector<int>& numbers, int n, string& error) {

    int limit = 1 << n;         // Anas: limit = 2 to the power of the number of variables

    set<int> s;                 // Anas : We use a set to eliminate duplicates and sort the numbers. (Suggested by Claude AI)

    size_t i = 0;
    while (i < numbers.size())
    {
        if(!s.insert(numbers.at(i)).second) {           // Anas: insert() returns a pair, second = 0 if an element already exists. 
            error = "\nDuplicate Numbers: " + to_string(numbers.at(i));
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
bool validateNoOverlap(const vector<int>& minterms, const vector<int>& dc, string& error) {

    set<int> s;

    for (size_t i = 0; i < minterms.size(); i++)
    {
        s.insert(minterms.at(i));
    }

    for (size_t i = 0; i < dc.size(); i++)
    {
        if(!(s.insert(dc.at(i)).second))            // Anas: we use the return value of the insert function to determine if there are values
        {
            error = "Minterms and Dont Cares Overlap.\n";
            return false;
        }
        
    }

    return true;
    
}

bool parseFileInput(ifstream& file, int& var_num, string& minterms_line, string& dc_line) {

    string line; 

    if (!file.is_open()) return false;
    
        getline(file, line);
        if (!line.empty() && line.back() == '\r') line.pop_back();      // anas: removes any trailing \r at the end of a line
        
        try { 
            size_t pos = 0;
            var_num = stoi(line, &pos);
            if (pos != line.size()) return false;       // Anas: check if stoi consumed more than character
         }
        catch (...) { return false; }           // Anas: this one too var_num = stoi(line); could throw excpetions, so we changed it to use a try catch block
        
        if(!getline(file, minterms_line)) return false;       

        if (!minterms_line.empty() && minterms_line.back() == '\r') minterms_line.pop_back();
        
        getline(file, dc_line);
        if (!dc_line.empty() && dc_line.back() == '\r') dc_line.pop_back();

        
    //    Anas: This part handles the extra lines after the third line
     string extra;
    while (getline(file, extra))
    {
        if (!extra.empty() && extra.back() == '\r') extra.pop_back();
        if (!extra.empty()) return false;       // real content after line 3
    }

        return true;

}
bool parseLine(char& min_or_max, const string& line, vector<int>& numbers) {
    stringstream ss(line);                  // Anas: We treat the string as a stream to be able to parse effecitvely (Suggested by Claude AI)
    string token;
    bool first = true;                 // this determines whether the first term is a minterm or a maxterm

    if (!line.empty() && line.back() == ',') return false;      // Anas: rejects extra commas


    while (getline(ss, token, ','))
    {

        if (token.empty())
            return false;

        if (token.size() < 2)          
            return false;

        char c = token[0];          // c has either 'm' or M' 

        if (first)
        {
            min_or_max = c;         // first loop determines whether the line has minterms or maxterms
            first = false;
        }
        else if (c != min_or_max)
            return false;

        

        try {
                    // anas: this part rejects any trailing garbage (m3x, m  6)
        string numPart = token.substr(1);
        size_t pos = 0;
        int value = stoi(numPart, &pos);
        if (!isdigit(static_cast<unsigned char>(numPart[0]))) return false;         // covers input like m 5 or m+5
        if (pos != numPart.size()) return false;    // anas: stoi didn't consume the whole string
        
        numbers.push_back(value); // Anas: take the number after the type ie. "m4" and add it to the array of numbers
        }
        catch (...) {                  
            return false;
        }       

    // Anas: the numbers.push_back(stoi(token.substr(1))); threw exceptions when it found no numbers, so Claude suggested we use 
    // a try catch block and return false. 
}



    return true;

}

vector<int> maxToMin(const vector<int>& maxterms, const vector<int>& dc, int n)
{
    int limit = 1 << n;         
    vector<int> minterms;
    set<int> excluded;


    for (size_t i = 0; i < max(maxterms.size(), dc.size()); i++)
    {
        if (i < maxterms.size()) excluded.insert(maxterms.at(i));
        if (i < dc.size()) excluded.insert(dc.at(i));
    }

    for (int j = 0; j < limit; j++)
    {
        if (!(excluded.count(j))) minterms.push_back(j);
    }



    return minterms;

}
