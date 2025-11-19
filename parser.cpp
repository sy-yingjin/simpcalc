#include <fstream>
#include <ctype.h>
#include <regex>
#include <string>
#include <filesystem>

#include <iostream>
using namespace std;
using namespace filesystem;


// GLOBAL VARIABLES
int lineNumber = 0;
int currentTokenIndex = 0;
string line, token;
string tokens[];
bool error = false;



// parse

string get_token() {
    // returns the next token
    currentTokenIndex++;
    return tokens[currentTokenIndex];  
}


bool is_rel ( string token ) {
    if ((token == "LessThan") || (token == "Equal") ||
        (token == "GreaterThan") || (token == "GTEqual") ||
        (token == "NotEqual") || (token == "LTEqual")) 
    {
        return true;
    }
    else { return false; }
}

bool is_condition () {
    
}

bool is_expression( string token ) {

}

int identifier() {
    if (get_token() == "Assign") {
        if (is_expression(get_token())) {
            if (get_token() == "Semicolon") {
                // valid identifier
                cout << "Assignment Statement Recognized" << endl;
            }
            else {
                cout << "Parse Error: Semicolon expected." << endl;
                error = true;
            }
        }
    } 
    else {
        cout << "Parse Error: Assign expected." << endl;
        error = true;
    }

}



int print() {

}

int ifStatement() {

}

int is_statement ( string token ) {
    if (token == "Identifier") {
        identifier();
    }
    else if (token == "Print") {
        print();
    }
    else if (token == "If") {
        ifStatement();

    }
}

int program( string token ) {
    if (token == "block") {

    }
    else if (token == "EndOfFile") {

    }
    else {
        // error
    }
}

int is_block( string token ) {
    if (is_statement(token)) {

    }
    else if (is_block(token)) {
        return true;
    }
    else {
        // return empty
        return;
    }
}


// insert getting input

int main() {
    path currentPath = current_path();

    // Go through each file in directory
    // https://en.cppreference.com/w/cpp/filesystem/directory_iterator.html
    for ( const auto& entry : directory_iterator(currentPath) ) {

        // Check if the file is a text file and not something else
        if ( entry.path().extension() == ".txt" ) {
            string filename = entry.path().filename().string();

            cout << filename << endl;
            // Check if the file has "input" in it
            // https://www.tutorialspoint.com/cpp_standard_library/cpp_regex_match.htm
            if ( regex_match( filename, regex(".*\\output_scan.*\\.txt") ) ) {

                // READ THE INPUT FILE
                // https://cplusplus.com/reference/fstream/ifstream
                ifstream the_file(entry.path());
                if ( !the_file.is_open() ) {
                    cout << "could not open the file " << filename << endl;
                    return 1;
                }

                // Replace "input" with "output_parse"
                // https://www.geeksforgeeks.org/cpp/regex_replace-in-cpp-replace-the-match-of-a-string-using-regex_replace
                string new_file = regex_replace( filename, regex("scan"), "parse" );
                path out_path = currentPath / new_file;

                // OPEN AN OUTPUT FILE
                // https://cplusplus.com/reference/fstream/ofstream
                // guide i'm following for this
                // https://www.geeksforgeeks.org/cpp/file-system-library-in-cpp-17
                ofstream out_file(out_path);
                if ( !out_file.is_open() ) {
                    cout << "could not open the output file " << new_file << endl;
                    return 1;
                }

                // array that has all the tkens
                // iterate through the lines
                while ( getline(the_file, line) ) {

                    // iterate through each character to get token
                    for ( int i=0; i<line.length(); i++ ) {
                        char c = line[i];
                        // stop at the white space
                        if ( isspace(c) ) {
                            break;
                        }
                        token += c;
                    }

                    tokens[lineNumber] = token;
                    lineNumber++;

                }

                // Start parsing
                program( tokens[0] );

                

                // End of File Token
                out_file << "EndofFile";
                cout << "Finished scanning " << filename << endl;

                the_file.close();
                out_file.close();

            }
        }
    }

    return 0;
}


