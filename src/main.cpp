#include <iostream>
#include "parser.h"
#include <string>

using namespace std;

int main(int argc, char* argv[])
{   // This is to make sure that the user provide an input file path in the command line
    if (argc < 2) 
    {
        cerr <<"Errror: No input file provided!" << endl; 
        cerr <<"Usage: " << argv[0] << " (input file path)" << endl;
        return 1;
    }

    

    string filename = argv[1];
    ifstream inputFile(filename);

    if(!inputFile.is_open())
    {
        cerr << "Error: Could not open file " << filename << endl;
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

    char termType = 'm';
    vector<int> terms;
    vector<int> dontCares;

    //parsing minter/maxterm line
    if (!parseLine(termType, mintermsLine, terms))
    {
        cerr << "Error: Invalid syntax in minterm/maxterm line." << endl;
        return 1;
    }


    //parse dont-care line
    char dcPrefix = 'd';
    if (!parseLine(dcPrefix, dcLine, dontCares)) {
        cerr << "Error: Invalid syntax in don't-care line." << endl;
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


    cout << "==================================================" << endl;
    cout << "   Quine-McCluskey Logic Minimizer - Starting    " << endl;
    cout << "==================================================" << endl;
    cout << "Number of Variables : " << numVars << endl;
    cout << "The type : " << (termType == 'M' ? "Maxterms (M)" : "Minterms (m)") << endl;
    cout << "Terms     : ";
    for(size_t i = 0; i< terms.size(); i++)
    {
        cout << termType << terms[i] << " ";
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

    return 0;
}
