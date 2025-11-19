#include <fstream>
#include <ctype.h>
#include <regex>
#include <string>
#include <filesystem>

#include <iostream>
using namespace std;
using namespace filesystem;

// Global Variables
bool errorCheck;
int outLength = 20;
int lineNumber = 0;

string holder;

int getlinenum() {
    return lineNumber;
}

string tokenLength( string token ) {
    // evens out the indentation of the tokens
    int spaces = (outLength - token.length());

    for ( int i = 0; i < spaces; i++ ) {
        token += " ";
    }
    return token;
}

string gettoken( string symbol ) {
    // for the symbols that have pushback
    // or are more finnicky than a single character
    int symbolSize = symbol.length();

    int errorNum = getlinenum();

    // CHECK FOR LEXICAL KEYWORDS
    if (symbol == "PRINT") {
        return "Print";
    } else if (symbol == "IF") {
        return "If";
    } else if (symbol == "ELSE") {
        return "Else";
    } else if (symbol == "ENDIF") {
        return "Endif";
    } else if (symbol == "SQRT") {
        return "Sqrt";
    } else if (symbol == "AND") {
        return "And";
    } else if (symbol == "OR") {
        return "Or";
    } else if (symbol == "NOT") {
        return "Not";
    }

    for ( int i = 0; i < symbolSize; i++) {
        char c = symbol[0];

        // CHECK FOR IDENTIFIER
        if ( isalpha(c) || c == '_' ) {
            for ( int i = 1; i < symbolSize; i++ ) {
                if ( !isalnum(c) && c != '_' ) {
                    errorCheck = true;
                    return "Lexical Error at line " + to_string(getlinenum()) + ": Invalid identifier \nError\n";
                }
            }

            return "Identifier";
        }
    }

    return 0;
}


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
            if ( regex_match( filename, regex(".*\\input.*\\.txt") ) ) {

                // READ THE INPUT FILE
                // https://cplusplus.com/reference/fstream/ifstream
                ifstream the_file(entry.path());
                if ( !the_file.is_open() ) {
                    cout << "could not open the file " << filename << endl;
                    return 1;
                }

                // Replace "input" with "output_scan"
                // https://www.geeksforgeeks.org/cpp/regex_replace-in-cpp-replace-the-match-of-a-string-using-regex_replace
                string new_file = regex_replace( filename, regex("input"), "output_scan" );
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


                // MAIN SCANNER BODY
                // go through the input
                string line;
                int lineNumber = 0;
                bool isString = false;
                bool isNum = false;

                while ( getline(the_file, line) ) {
                    lineNumber++;

                    // it's a new line and String is not closed
                    if ( isString ) {
                        out_file << "Lexical Error at line " << getlinenum() << ": Unterminated string \nError\n";
                        holder = "";
                        isString = false;
                    }

                    // iterate through each character of the line
                    for ( int i=0; i<line.length(); i++) {
                        char c = line[i];


                        // TOKEN FOR STRING
                        if ( c == '"' && isString == false ) {
                            holder += c;
                            isString = true;
                            continue;
                        } else if ( c == '"' && isString ) {
                            // end of string
                            holder += c;
                            out_file << tokenLength("String") << holder << endl;
                            holder = "";
                            isString = false;
                            continue;
                        } else if ( isString ) {
                            // continue the string
                            holder += c;
                            continue;
                        }

                        // TOKEN FOR COMMENT
                        // put this first in the loop because of the if check for comment
                        if ( c == '/' ) {
                            if ( line[i+1] == '/' ) {
                                // This means this is a comment
                                // so we should ignore the rest of the line
                                holder = "";
                                break;
                            }

                            out_file << tokenLength("Divide") << '/' << endl;
                            continue;
                        }

                        // TOKEN FOR NUMBER
                        if ( isdigit(c) && isNum == false ) {
                            holder += c;
                            isNum = true;
                            continue;

                        } else if ( !isdigit(c) && (line[i-1] == '+' || line[i-1] == '-') ) {
                            // invalid number
                            out_file << "Lexical Error at line " << getlinenum() << ": Invalid number format \nError\n";
                            holder = "";
                            isNum = false;
                            continue;
                        } else if ( !regex_match(string(1, c), regex("^[Ee|.|0-9|+-]$")) && isNum ) {
                            // end of number
                            isNum = false;

                            // Regex of Int, Float, E/e, +/-
                            if ( regex_match(holder, regex(R"(^[0-9]+(\.[0-9]+)?([eE][+-]?[0-9]+)?$)")) ) {
                                out_file << tokenLength("Number") << holder << endl;
                            } else {
                                out_file << "Lexical Error at line " << getlinenum() << ": Invalid number format \nError\n";
                            }

                            holder = "";
                            continue;
                        } else if ( isNum ) {
                            // continue the number
                            holder += c;
                            continue;
                        }

                        // TOKEN FOR IDENTIFIER OR KEYWORD
                        if ( isalpha(c) || c == '_' ) {
                            holder += c;

                            // continue to get the rest of the symbol
                            while ( i+1 < line.length() && (isalnum(line[i+1]) || line[i+1] == '_') ) {
                                holder += line[i+1];
                                i++;
                            }

                            string token = gettoken(holder);
                            if ( errorCheck ) {
                                out_file << token;
                                errorCheck = false;
                                holder = "";
                                continue;
                            }

                            out_file << tokenLength(token) << holder << endl;
                            holder = "";
                            continue;
                        }

                        // TOKEN FOR LEFT PAREN
                        if ( c == '(' ) {
                            out_file << tokenLength("LeftParen") << '(' << endl;
                            continue;
                        }

                        // TOKEN FOR RIGHT PAREN
                        if ( c== ')' ) {
                            out_file << tokenLength("RightParen") << ')' << endl;
                            continue;
                        }

                        // TOKEN FOR PLUS
                        if ( c == '+' ) {
                            out_file << tokenLength("Plus") << '+' << endl;
                            continue;
                        }

                        // TOKEN FOR MINUS
                        if ( c == '-' ) {
                            out_file << tokenLength("Minus") << '-' << endl;
                            continue;
                        }

                        // TOKEN FOR EQUAL
                        if ( c == '=' ) {
                            out_file << tokenLength("Equal") << '=' << endl;
                            continue;
                        }

                        // TOKEN FOR SEMICOLON
                        if ( c == ';' ) {
                            out_file << tokenLength("Semicolon") << ';' << endl;
                            continue;
                        }

                        // TOKEN FOR COMMA
                        if ( c == ',' ) {
                            out_file << tokenLength("Comma") << ',' << endl;
                            continue;
                        }

                        // TOKEN FOR ASSIGN AND COLON
                        if ( c == ':' ) {
                            if ( line[i+1] == '=' ) {
                                // This means this is an ASSIGN
                                out_file << tokenLength("Assign") << ":=" << endl;
                                i++; // skip the next character
                                continue;
                            }

                            out_file << tokenLength("Colon") << ':' << endl;
                            continue;
                        }

                        // TOKEN FOR MULTIPLY AND RAISE
                        if ( c == '*' ) {
                            if ( line[i+1] == '*' ) {
                                // This means this is a RAISE
                                out_file << tokenLength("Raise") << "**" << endl;
                                i++; // skip the next character
                                continue;
                            }

                            out_file << tokenLength("Multiply") << '*' << endl;
                            continue;
                        }

                        // TOKEN FOR LESS THAN AND LTEQUAL
                        if ( c == '<' ) {
                            if ( line[i+1] == '=' ) {
                                // This means this is an LTEQUAL
                                out_file << tokenLength("LTEqual") << "<=" << endl;
                                i++; // skip the next character
                                continue;
                            }

                            out_file << tokenLength("LessThan") << '<' << endl;
                            continue;
                        }

                        // TOKEN FOR GREATER THAN AND GTEQUAL
                        if ( c == '>' ) {
                            if ( line[i+1] == '=' ) {
                                // This means this is a GTEQUAL
                                out_file << tokenLength("GTEqual") << ">=" << endl;
                                i++; // skip the next character
                                continue;
                            }

                            out_file << tokenLength("GreaterThan") << '>' << endl;
                            continue;
                        }

                        // TOKEN FOR NOT EQUAL
                        if ( c == '!' ) {
                            if ( line[i+1] == '=' ) {
                                // This means this is a NOT EQUAL
                                out_file << tokenLength("NotEqual") << "!=" << endl;
                            } else {
                                out_file << "Lexical Error at line " << getlinenum() << ": Illegal character/character sequence \nError\n";
                            }

                            i++; // skip the next character
                            continue;
                        }

                        if ( c == '!' & line[i+1] == '=' ) {
                            // This means this is a NOT EQUAL
                            out_file << tokenLength("NotEqual") << "!=" << endl;
                            i++; // skip the next character
                            continue;
                        }

                        if ( !isspace(c) && c != '\n' ) {
                            // Catch all for unknown characters
                            out_file << "Lexical Error at line " << getlinenum() << ": Illegal character/character sequence \nError\n";
                        }

                    }
                }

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