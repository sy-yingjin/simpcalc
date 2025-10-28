#include <fstream>
#include <ctype.h>
#include <regex>
#include <filesystem>

#include <iostream>
using namespace std;
using namespace filesystem;

/**
    Scanner for a simple calculator
    I put a print statement per each token check
    so we can see in real time what each token being put
    into the out_file has

    Feel free to test and I can add my scanner HW code
    to the repo as a guide for what I'm using as a base for the code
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

            cout << filename << endl;
            // Check if the file has "input" in it
            // https://www.tutorialspoint.com/cpp_standard_library/cpp_regex_match.htm
            if ( regex_match( filename, regex(".*\\input.*\\.txt") ) ) {

                // READ THE INPUT FILE
                // https://cplusplus.com/reference/fstream/ifstream
                ifstream the_file(entry.path());
                if ( !the_file.is_open() ) {
                    cout << "could not open the file \n";
                    return 1;
                }

                // Replace "input" with "output"
                // https://www.geeksforgeeks.org/cpp/regex_replace-in-cpp-replace-the-match-of-a-string-using-regex_replace
                string new_file = regex_replace( filename, regex("input"), "output_scan" );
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

                string input, line;
                // Read each line from the_file
                // https://www.geeksforgeeks.org/cpp/read-file-using-ifstream-in-cpp
                while (getline(the_file, line)) {
                    // Store into input with linebreaks
                    cout << line << endl;
                    input += line;
                    input += "\n";
                }
                cout << endl;
                cout << input << endl;

                // empty string and token
                string holder, token;

                // just in case the scanner encounters an error
                bool breaker = false;

                
                // MAIN SCANNER BODY
                // go through the input
                for (int i=0; i<input.length(); i++){
                    char c = input[i];

                    // TOKEN FOR DIVIDE AND COMMENT
                    // put this first in the loop because of the if check for comment
                    if ( c == '/' && token != "DIVIDE" ) {
                        if ( i > 0 && !token.empty() ) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                            holder = "";
                        }

                        holder += c;
                        token = "DIVIDE";
                    } else if ( c == '/' && token == "DIVIDE" ) {
                        holder = "";
                        token = "COMMENT";

                    } else if ( c == '\n' && token == "COMMENT" ) {
                        // Onto the next line
                        token = "";

                    } else if ( c != '\n' && token == "COMMENT" ) {
                        // part of the comment
                        continue;
                    }

                    // TOKEN FOR LEFT PAREN
                    if ( c== '(' ) {
                        if (i > 0 && !token.empty()) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                        }
                        
                        out_file << "LEFT PAREN" << " " << "(" << endl;
                        cout << "LEFT PAREN" << " " << "(" << endl;
                        holder = "";
                        token = "";
                    }

                    // TOKEN FOR RIGHT PAREN
                    if ( c== ')' ) {
                        if (i > 0 && !token.empty()) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                        }

                        out_file << "RIGHT PAREN" << " " << ")" << endl;
                        cout << "RIGHT PAREN" << " " << ")" << endl;
                        holder = "";
                        token = "";
                    }

                    // TOKEN FOR PLUS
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

                    // TOKEN FOR MINUS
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

                    // TOKEN FOR EQUAL
                    if ( c == '=' ) {
                        if (i > 0 && !token.empty()) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                        }

                        out_file << "EQUAL" << " " << "=" << endl;
                        cout << "EQUAL" << " " << "=" << endl;
                        holder = "";
                        token = "";
                    }

                    // TOKEN FOR SEMICOLON
                    if ( c == ';' ) {
                        if (i > 0 && !token.empty()) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                        }

                        out_file << "SEMICOLON" << " " << ";" << endl;
                        cout << "SEMICOLON" << " " << ";" << endl;
                        holder = "";
                        token = "";
                    }

                    // TOKEN FOR COMMA
                    if ( c == ',' ) {
                        if (i > 0 && !token.empty()) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                        }

                        out_file << "COMMA" << " " << "," << endl;
                        cout << "COMMA" << " " << "," << endl;
                        holder = "";
                        token = "";
                    }

                    // TOKEN FOR ASSIGN AND COLON
                    if ( c == ':' && token != "ASSIGN" ) {
                        if ( i > 0 && !token.empty() ) {
                            out_file << token << " " << holder << endl;
                            cout << token << " " << holder << endl;
                            holder = "";
                        }
                        holder += c;
                        token = "ASSIGN";
                    } else if ( c == '=' && token == "ASSIGN" ) {
                        out_file << token << " " << ":=" << endl;
                        cout << "ASSIGN" << " " << ":=" << endl;
                        
                        holder = "";
                        token = "";
                    } else if ( token=="ASSIGN" && c != "=" ) {
                        token = "COLON";
                        out_file << token << " " << ":" << endl;
                        cout << "COLON" << " " << ":" << endl;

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

    return 0;
}