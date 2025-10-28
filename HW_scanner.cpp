#include <fstream>
#include <ctype.h>
#include <regex>
#include <filesystem>

#include <iostream>
using namespace std;
using namespace filesystem;

/**
    Program looks for any file that STARTS with input
        and outputs a file that is similar to input but with "output".
        This took way too many google searches.

    Arguments needed to start program:
        ./scanner
        or whatever you named the executable

    I didn't delete any print statements so
        you can still see the contents of <input_file> and <output_file>
        in the terminal.
**/

int main() {
    path currentPath = current_path();
    cout << "Current path is " << currentPath << endl;

    // Go through each file in directory
    // https://en.cppreference.com/w/cpp/filesystem/directory_iterator.html
    for ( const auto& entry : directory_iterator(currentPath) ) {

        // Check if the file is a text file and not something else
        if ( entry.path().extension() == ".txt" ) {
            string filename = entry.path().filename().string();

            // Check if the file has "input" in it
            // https://www.tutorialspoint.com/cpp_standard_library/cpp_regex_match.htm
            if ( regex_match( filename, regex("input.*\\.txt") ) ) {

                // READ THE INPUT FILE
                // https://cplusplus.com/reference/fstream/ifstream
                ifstream the_file(entry.path());
                if ( !the_file.is_open() ) {
                    cout << "could not open the file \n";
                    return 1;
                }

                // Replace "input" with "output"
                // https://www.geeksforgeeks.org/cpp/regex_replace-in-cpp-replace-the-match-of-a-string-using-regex_replace
                string new_file = regex_replace( filename, regex("input"), "output" );
                path out_path = currentPath / new_file;

                // OPEN AN OUTPUT FILE
                // https://cplusplus.com/reference/fstream/ofstream
                // guide i'm following for this
                // https://www.geeksforgeeks.org/cpp/file-system-library-in-cpp-17
                ofstream out_file(out_path);
                if ( !out_file.is_open() ) {
                    cout << "could not open the output file \n";
                    return 1;
                }

                // Read the string from the input file
                // https://www.geeksforgeeks.org/cpp/read-file-using-ifstream-in-cpp
                string input;
                getline(the_file, input);
                cout << "Read from file: " << input << endl;

                // empty string and token
                string holder = "";
                string token = "";
                // just in case the scanner encounters an error
                bool breaker = false;
                

                // MAIN SCANNER
                // go through the input
                for (int i=0; i<input.length(); i++) {
                    // I'm too lazy to write input[i] repeatedly
                    char c = input[i];

                    // ERROR CHECK
                    // Checks if there was an incomplete ASSIGN
                    if ( token=="ASSIGN" && c != '=') {
                        breaker = true;
                        out_file << "Lexical Error reading character \"" << input[i-1] << "\"" << endl;
                        cout << "Lexical Error reading character \"" << input[i-1] << "\"" << endl;
                        break;
                    }

                    // ERROR CHECK
                    // Checks for unrecognized characters
                    if ( !isdigit(c) && c != '=' && c != '+' && c != '-' && !isspace(c) ) {
                        breaker = true;
                        out_file << "Lexical Error reading character \"" << c << "\"" << endl;
                        cout << "Lexical Error reading character \"" << c << "\"" << endl;
                        break;
                    }

                    // Check if c is a (first) digit
                    // https://www.programiz.com/cpp-programming/library-function/cctype/isdigit
                    if ( isdigit(c) && token!="NUM" ) {
                        // Print the previous token before starting NUM
                        // unless its the first character in the string
                        if ( (i > 0) && !token.empty() ) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                            holder = "";
                        }
                        holder += c;
                        token = "NUM";
                    
                    // continue adding the digit if it's still NUM
                    } else if ( isdigit(c) && token=="NUM") {
                        holder += c;
                    }

                    // Checks if c is a white space
                    // https://www.programiz.com/cpp-programming/library-function/cctype/isspace
                    // Restarts the token and holder
                    if ( isspace(c) && !token.empty() ) {
                        out_file << token << " " << holder << endl;
                        cout << token << " " << holder << endl;
                        holder = "";    
                        token = "";
                    }

                    // Checks if c is an = 
                    if ( c == '=' && token!="ASSIGN" ) {
                        if (i > 0 && !token.empty()) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                            holder = "";
                        }
                        holder += c;
                        token = "ASSIGN";
                    // Checks if c is the second = in ASSIGN
                    } else if ( c == '=' && token=="ASSIGN" ) {
                        out_file << token << " " << "==" << endl;
                        cout << "ASSIGN" << " " << "==" << endl;
                        // Reset it
                        holder = "";
                        token = "";
                    }

                    // Checks if c is a +
                    if ( c == '+' ) {
                        if (i > 0 && !token.empty()) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                        }
                        
                        out_file << "PLUS" << " " << "+" << endl;
                        cout << "PLUS" << " " << "+" << endl;
                        holder = "";
                        token = "";
                    }

                    // Checks if c is a -
                    if ( c == '-' ) {
                        if (i > 0 && !token.empty()) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                        }

                        out_file << "MINUS" << " " << "-" << endl;
                        cout << "MINUS" << " " << "-" << endl;
                        holder = "";
                        token = "";
                    }
                }

                // Prints out the last token if the scanner doesn't encounter an error
                if (!breaker) {
                    out_file << token << " " << holder << endl;
                    cout << token << " " << holder << endl;
                }

                the_file.close();
                out_file.close();
            }
        }
    }
}