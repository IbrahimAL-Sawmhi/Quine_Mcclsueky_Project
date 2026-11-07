#include "QM.h"
#include <iostream>
#include <algorithm>


string intToBinary (int num, int numVars)
{
    string binary = "";
    for(int i =numVars - 1; i >=0; i--) // we count from numVars -1 so the MSB is written first
    {

        binary += ((num >> i) & 1) ? '1' : '0'; //Here the bitwise operation work directly on the binary representaion of the decimal number
    }
    return binary;
}

int countAllOnes (const string& bitStr)
{
    int ones = 0; // we will count all ones, to sort terms into groups by 1 count, and for merging.
    for(char c : bitStr) {
        if (c == '1') ones++;
    }


    return ones;
}

bool adjDifferenceOne(const string& str1, const string& str2, string& combinedStr)
{
     // for example str1 = "0101" and str2 = "0100"
    int countDiffer = 0;
    int diffPos = 0;

    for(size_t i =0; i < str1.length(); i++) 
    {
        if(str1[i] != str2[i])
        {
            if(str1[i] == '-' || str2[i] == '-') // Dashes must match exaclty, we cannot combine if dashes differ.
            {
                return false;
            }
            countDiffer++;

            //this is an early exit if more that 1 bit differs, 
            if(countDiffer > 1)
            {
                return false;
            }

            diffPos = i;
            
        }
    }

    //only copy and construct the output string if exaclty 1 bit differed
    if(countDiffer == 1)
    {

        combinedStr = str1;
        combinedStr[diffPos] = '-';
        return true;
    }
    
    return false;
}

vector<Term> generatePrimeImplicants(const vector<int>& minterms, const vector<int>& dontCares, int numVars) {
    vector<Term> currentTerms;
    vector<Term> primeImplicants;

    // Combine minterms and don't-care terms into one list.
    vector<int> allInputs = minterms; // copy all minterms in allinputs
    allInputs.insert(allInputs.end(), dontCares.begin(), dontCares.end()); /*this will append all the don't care values to the end of the vector, 
    this is because the algoritm allows don't care terms to be involved in the combining*/ 
    

    // Convert each input into a binary term.
    for (int val : allInputs) {
        Term newTerm; //initallh bit_string = "", convered_terms = "", combined = false
        newTerm.bit_string = intToBinary(val, numVars); 
        newTerm.covered_terms.insert(val);
        newTerm.combined = false;
        currentTerms.push_back(newTerm);
    }
    //untill here we did not combine anything, we just prepared the term.
    bool keepsCombining = true;

    // Keep combining terms until no more combinations are possible.
    while (keepsCombining) {
        keepsCombining = false; // we set it immediately to false because we are assuming that no combinations are here till we actually find a pair that can be combined
        vector<Term> nextTerms;
        set<string> addedBitStrings; // This one is for preventing the dublicates from being added, like if two different pairs gave us -11 then we only want to add it once.

        
        //we put all terms by their count of 1s (0 up to numVars)
        vector<vector<size_t>> groups(numVars +1 );
        for(size_t i = 0; i <currentTerms.size(); i++)
        {
            int ones = countAllOnes(currentTerms[i].bit_string);
            groups[ones].push_back(i);
        }
        //size_t becasue the vecotr.size return unsigned integer
        //compare terms in group k only agains terms in group k+1
        for(int k =0; k < numVars; k++)
        {
            const vector<size_t>& groupk = groups[k];
            const vector<size_t>& groupkNext = groups[k+1];

            for(size_t first : groupk)
            {
                for (size_t second : groupkNext)
                {
                    string mergedBitString;

                if (adjDifferenceOne(currentTerms[first].bit_string,
                                   currentTerms[second].bit_string, mergedBitString)) // here we compare all pairs and then check wither they differ by on bit. 
                                   {

                    // Mark both terms because they have been combined.
                    currentTerms[first].combined = true;
                    currentTerms[second].combined = true;
                    keepsCombining = true;

                                     // Avoid adding the same binary term more than once.
                     if (addedBitStrings.find(mergedBitString) == addedBitStrings.end()) //if the merged string is not in the set then go inside the block
                    {
                        Term newTerm;
                        newTerm.bit_string = mergedBitString;

                        // Merge the terms covered by both parent terms.
                        newTerm.covered_terms = currentTerms[first].covered_terms;
                        newTerm.covered_terms.insert // range insertion
                        (
                            currentTerms[second].covered_terms.begin(),
                            currentTerms[second].covered_terms.end()
                        );

                        newTerm.combined = false;
                        nextTerms.push_back(newTerm);
                        addedBitStrings.insert(mergedBitString);

                }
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
    vector<Term> ePI; //to store epi
    set<size_t> choosenEpiIndex; // to store their indecies

    // checking which prime implicatns cover each minter.

    for( int m : minterms)
    {
        vector<size_t> coverPiIndices; //to store the i ndexes of all PI that cover the current minterm

        for(size_t i = 0; i < primeImplicants.size(); i++)
        {
                if(primeImplicants[i].covered_terms.count(m) > 0) //if we find the minter inside the PI's covered term, then we add the index of that PI. using the count built in is faster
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
}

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

// finds all minimized solutions by checking subsets of PIs that cover remaining minterms
vector<string> getMinimizedExpressions(const vector<Term>& primeImplicants, const vector<Term>& ePI, const vector<int>& uncoveredMins)
{
    vector<string> results;
    
    // if essential prime implicamts (EPIs) already cover everything, return the single expression formed by EPIs
    if (uncoveredMins.empty()) {
        string expr = "";
        for (size_t i = 0; i < ePI.size(); i++) {
            expr += termToBooleanExpression(ePI[i].bit_string);
            if (i < ePI.size() - 1) expr += " + ";
        }
        results.push_back(expr.empty() ? "1" : expr);
        return results;
    }

    //  collect all PIs that are NOT already in EPIs
    vector<Term> candidatePIs;
    for (const auto& pi : primeImplicants) {
        bool isEpi = false;
        for (const auto& epi : ePI) {
            if (pi.bit_string == epi.bit_string) {
                isEpi = true;
                break;
            }
        }
        if (!isEpi) {
            candidatePIs.push_back(pi);
        }
    }

    auto coversAll = [&](const vector<Term>& subset) {
        set<int> covered;
        for (const auto& term : ePI) {
            for (int m : term.covered_terms) covered.insert(m);
        }
        for (const auto& term : subset) {
            for (int m : term.covered_terms) covered.insert(m);
        }
        for (int m : uncoveredMins) {
            if (covered.find(m) == covered.end()) return false;
        }
        return true;
    };

    // Find minimal subsets by checking combinations starting from size 1 upwards
    vector<vector<Term>> validMinimalSubsets;
    int n = candidatePIs.size();
    bool found = false;

    for (int k = 1; k <= n && !found; k++) {
        string bitmask(k, 1);
        bitmask.resize(n, 0);
        
        do {
            vector<Term> currentSubset;
            for (int i = 0; i < n; ++i) {
                if (bitmask[i]) {
                    currentSubset.push_back(candidatePIs[i]);
                }
            }
            if (coversAll(currentSubset)) {
                validMinimalSubsets.push_back(currentSubset);
                found = true;
            }
        } while (prev_permutation(bitmask.begin(), bitmask.end()));
    }

    if (validMinimalSubsets.empty()) {
        vector<Term> combined = ePI;
        string expr = "";
        for (size_t i = 0; i < combined.size(); i++) {
            expr += termToBooleanExpression(combined[i].bit_string);
            if (i < combined.size() - 1) expr += " + ";
        }
        results.push_back(expr.empty() ? "0" : expr);
        return results;
    }

    // Convert each valid minimal subset into an expression string, ensuring no duplicates
    set<string> uniqueExprs;
    for (const auto& subset : validMinimalSubsets) {
        vector<Term> finalTerms = ePI;
        finalTerms.insert(finalTerms.end(), subset.begin(), subset.end());
        
        // Sort terms for consistent ordering
        sort(finalTerms.begin(), finalTerms.end(), [](const Term& a, const Term& b) {
            return a.bit_string < b.bit_string;
        });

        string expr = "";
        for (size_t i = 0; i < finalTerms.size(); i++) {
            expr += termToBooleanExpression(finalTerms[i].bit_string);
            if (i < finalTerms.size() - 1) {
                expr += " + ";
            }
        }
        uniqueExprs.insert(expr);
    }

    for (const string& e : uniqueExprs) {
        results.push_back(e);
    }

    return results;
}

string convertToNand(const string& minimizedExpr) // converts the minimized sum of products expression into a NAND version
{
    if (minimizedExpr == "0") return "0";
    if (minimizedExpr == "1") return "1";

vector<string> terms;
    string temp = "";
    for (size_t i = 0; i < minimizedExpr.length(); i++) {
        if (i + 2 < minimizedExpr.length() && minimizedExpr[i] == ' ' && minimizedExpr[i+1] == '+' && minimizedExpr[i+2] == ' ') {
            terms.push_back(temp);
            temp = "";
        i += 2;
        } else {
            temp += minimizedExpr[i];
        }
    }
    if (!temp.empty()) {
        terms.push_back(temp);
    }
if (terms.size() == 1) {
        return "NAND(" + terms[0] + ")"; // when there is only one term
    }

    // converting OR terms into NAND
    string nandResult = "NAND(";
    for (size_t i = 0; i < terms.size(); i++) {
        nandResult += "NAND(" + terms[i] + ")";
        if (i < terms.size() - 1) {
            nandResult += ", ";
        }
    }
    nandResult += ")";
    return nandResult;
}

// Generate a Verliog module using primatives
string generateVerilogCode(const string& minimizedExpr, int numVars)
{
    // Helper lambda to generate the standard module header
    auto getModuleHeader = [numVars]() {
        string header = "module boolean_func (\n  input ";
        for (int i = 0; i < numVars; i++) {
            header += string(1, 'A' + i) + (i == numVars - 1 ? "" : ", ");
        }
        header += ",\n  output out\n);\n\n";
        return header;
    };

    if (minimizedExpr == "0") {
        return getModuleHeader() + "  assign out = 1'b0;\nendmodule\n";
    }
    if (minimizedExpr == "1") {
        return getModuleHeader() + "  assign out = 1'b1;\nendmodule\n";
    }

    // Split product terms separated by " + "
    vector<string> terms;
    string temp = "";
    for (size_t i = 0; i < minimizedExpr.length(); i++) {
        if (i + 2 < minimizedExpr.length() && minimizedExpr[i] == ' ' && minimizedExpr[i+1] == '+' && minimizedExpr[i+2] == ' ') {
            terms.push_back(temp);
            temp = "";
            i += 2;
        } else {
            temp += minimizedExpr[i];
        }
    }
    if (!temp.empty()) terms.push_back(temp);

    string verilog = getModuleHeader();

    // Track which variables actually need a NOT gate to avoid unused inverters
    vector<bool> needsNot(numVars, false);
    vector<vector<string>> parsedTerms(terms.size());

    for (size_t t = 0; t < terms.size(); t++) {
        string lit = "";
        for (size_t k = 0; k < terms[t].length(); k++) {
            if (terms[t][k] == ' ') {
                if (!lit.empty()) {
                    parsedTerms[t].push_back(lit);
                    if (lit.length() > 1 && lit[1] == '\'') {
                        needsNot[lit[0] - 'A'] = true;
                    }
                    lit = "";
                }
            } else {
                lit += terms[t][k];
            }
        }
        if (!lit.empty()) {
            parsedTerms[t].push_back(lit);
            if (lit.length() > 1 && lit[1] == '\'') {
                needsNot[lit[0] - 'A'] = true;
            }
        }
    }

    // Only declare NOT gates for variables that are actually inverted
    for (int i = 0; i < numVars; i++) {
        if (needsNot[i]) {
            char varName = 'A' + i;
            verilog += "  wire " + string(1, varName) + "_not;\n";
            verilog += "  not n_" + string(1, varName) + " (" + string(1, varName) + "_not, " + string(1, varName) + ");\n";
        }
    }
    verilog += "\n";

    // Declare wires for each product term
    vector<string> termWires;
    for (size_t t = 0; t < terms.size(); t++) {
        string tWire = "term_" + to_string(t);
        termWires.push_back(tWire);
        verilog += "  wire " + tWire + ";\n";

        // Use 'buf' for single-literal terms, 'and' for multi-literal terms
        if (parsedTerms[t].size() == 1) {
            string l = parsedTerms[t][0];
            string signal = (l.length() > 1 && l[1] == '\'') ? string(1, l[0]) + "_not" : l;
            verilog += "  buf b" + to_string(t) + " (" + tWire + ", " + signal + ");\n";
        } else {
            verilog += "  and a" + to_string(t) + " (" + tWire;
            for (const auto& l : parsedTerms[t]) {
                if (l.length() > 1 && l[1] == '\'') {
                    verilog += ", " + string(1, l[0]) + "_not";
                } else {
                    verilog += ", " + l;
                }
            }
            verilog += ");\n";
        }
    }
    verilog += "\n";

    // Final output stage using pure primitives
    if (terms.size() == 1) {
        verilog += "  buf final_buf (out, " + termWires[0] + ");\n";
    } else {
        verilog += "  or final_or (out";
        for (const auto& tw : termWires) {
            verilog += ", " + tw;
        }
        verilog += ");\n";
    }

    verilog += "endmodule\n";
    return verilog;
}
