#include <iostream>
#include <fstream>
#include "parser.h"
#include <string>
#include <vector>
#include "QM.h"
using namespace std;


int main(int argc, char* argv[])
{   // This is to make sure that the user provide an input file path in the command line
    if (argc < 2) 
    {
        cerr <<"Error: No input file provided!" << endl; 
        cerr <<"Usage: " << argv[0] << " (input file path)" << endl;
        return 1;
    }   
    
    string filename = argv[1];
    ifstream inputFile(filename);   
    if(!inputFile.is_open())
    {
        cerr << "Error: Could not open file " << filename << endl;
        return 1;           // Anas: added return 1;
    }   
    int numVars = 0;
    string mintermsLine = "";
    string dcLine = ""; 
    // Here we are reading lines 1-3 from the files
    if (!parseFileInput(inputFile, numVars, mintermsLine, dcLine)) {
        cerr << "Error: Failed to read the 3 required lines from " << filename << endl;
        inputFile.close();
        return 1;
    }
    inputFile.close();  
    if (numVars <= 0 || numVars > 20)   {       // max number of terms is 2^10 
        cerr << "Error: Number of Variables out of range." << endl;
        return 1;       // Anas: checking number of variables.
    }   
    char termType = 'm';
    vector<int> terms;
    vector<int> dontCares;  
    //parsing minter/maxterm line
    if (!parseLine(termType, mintermsLine, terms))
    {
        cerr << "Error: Invalid syntax in minterm/maxterm line." << endl;
        return 1;
    }   
    if (termType != 'm' && termType != 'M'){
        cerr << "Error: Prefix should be 'm' or 'M'." << endl;  // Anas: added extra check
        return 1;
    }   
    //parse dont-care line
    char dcPrefix = 'd';
    if (!parseLine(dcPrefix, dcLine, dontCares)) {
        cerr << "Error: Invalid syntax in don't-care line." << endl;
        return 1;
    }   
    if (dcPrefix != 'd' && dcPrefix != 'D'){    
        cerr << "Error: Prefix should be 'd' or 'D'." << endl;  // Anas: added extra check
        return 1;
    }  
    //checking limits and dublicates
    string error = "";
    if(!checkNums(terms, numVars, error))
    {
        cerr << "Error in minterms/maxterms: " << error << endl;
        return 1;
    }
    if(!checkNums(dontCares, numVars, error))
    {
        cerr << "Error in dont cares: " << error << endl;
        return 1;
    }   
    //validate no overlapping between doncares and terms
    if(!validateNoOverlap(terms, dontCares, error))
    {
        cerr << "Validation Error: " << error << endl;
        return 1;
    }   
    if (termType == 'M') {
    terms = maxToMin(terms, dontCares, numVars);        // Anas: if maxterms are entered, switch them to minterms.
    termType = 'm';
}

    cout << "==================================================" << endl;
    cout << "   Quine-McCluskey Logic Minimizer - Starting    " << endl;
    cout << "==================================================" << endl;
    cout << "Number of Variables : " << numVars << endl;
    cout << "The type : " << (termType == 'M' ? "Maxterms (M)" : "Minterms (m)") << endl;
    cout << "Terms     : ";
    
    set<int> ordered_terms;

    for(size_t i = 0; i< terms.size(); i++)
    {
        ordered_terms.insert(terms.at(i));
    }

    for (int term : ordered_terms)
    {
        cout << termType << term << " ";
    }
    cout << endl;
    
    cout << "Don't-Care Terms : ";
    if(dontCares.empty()){
        cout << "None";
    }
    else{
         for(size_t i = 0; i< dontCares.size(); i++)
    {
        cout << "d" << dontCares[i] <<  " ";
    }
    }

    cout << endl;


    // Phase 1: Generate Prime Implicants 
    vector<Term> pis = generatePrimeImplicants(terms, dontCares, numVars);

    cout << "\n--------------------------------------------------" << endl;
    cout << " Prime Implicants (PIs): " << endl;
    cout << "--------------------------------------------------" << endl;
    for (const auto& pi : pis) {
        cout << "Binary: " << pi.bit_string << " | Covered Terms: { ";
        for (int t : pi.covered_terms) {
            cout << t << " ";
        }
        cout << "}" << endl;
    }


    //phase 2: Generate Essential prime Implicants 
    vector<int> uncovered;
     vector<Term> ePis = EssentialPI(pis, terms, uncovered);

     cout << "\n--------------------------------------------------" << endl;
    cout << " Essential Prime Implicants (EPIs): " << endl;
    cout << "--------------------------------------------------" << endl;
    for (const auto& epi : ePis) {
        cout << "Binary: " << epi.bit_string << endl;
    }

    cout << "\nUncovered Minterms: ";
    if (uncovered.empty()) {
        cout << "None" << endl;
    } else {
        for (int m : uncovered) {
            cout << termType << m << " ";
        }
        cout << endl;
    }

        // phase 3: Getting the minimized Boolean expressions
    vector<string> solutions = getMinimizedExpressions(pis, ePis, uncovered);

    cout << "\n--------------------------------------------------" << endl;
    cout << " Minimized Boolean Expression(s): " << endl;
    cout << "--------------------------------------------------" << endl;
    for (size_t i = 0; i < solutions.size(); i++) {
        if (solutions.size() > 1) cout << "  Solution " << (i + 1) << ": ";
        else cout << "  ";
        cout << "F = " << solutions[i] << endl;
    }

    // phase 4: Convert each solution to NAND-only version
    cout << "\n--------------------------------------------------" << endl;
    cout << " NAND-Only Version(s): " << endl;
    cout << "--------------------------------------------------" << endl;
    for (size_t i = 0; i < solutions.size(); i++) {
        if (solutions.size() > 1) cout << "  Solution " << (i + 1) << ": ";
        else cout << "  ";
        cout << "F = " << convertToNand(solutions[i]) << endl;
    }
    cout << "==================================================" << endl;

 


// Generate Verilog Module using Primitives
vector<string> minimizedExprs = getMinimizedExpressions(pis, ePis, uncovered);
cout << "\n--------------------------------------------------" << endl;
    cout << " [Bonus] Verilog Module (Using Primitives): " << endl;
    cout << "--------------------------------------------------" << endl;
    if (!minimizedExprs.empty()) {
        string verilogCode = generateVerilogCode(minimizedExprs[0], numVars);
        cout << verilogCode;
    }
    cout << "==================================================" << endl;

}