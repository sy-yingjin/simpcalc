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
string tokens[] =
{
    "Identifier",
    "Assign",
    "Number",
    
};
bool error = false;

// parse
string get_token() {
    // returns the next token
    currentTokenIndex++;
    if (tokens[currentTokenIndex] == "Lexical") {
        error = true;
        cout << "Encountered Lexical Error." << endl; 
    }
    return tokens[currentTokenIndex];  
}

bool program( string token ) {
    // BLOCK
    if (is_block(token)) {
        if (get_token() == "EndOfFile") {
            return true;
        }
    }
    else {
        // error
        error = true;
    }
    return false;
}

bool is_block( string token ) {
    
    if (is_statement(token)) {
        if (is_block(get_token())) {
            return true;
        }
    }
    return false;
}

bool is_statement ( string token ) {
    if (token == "Identifier") {
        return identifier();
    }
    else if (token == "Print") {
        return print();
    }
    else if (token == "If") {
        return if_statement();
    }
    return false;
}

bool is_argfollow( string token ) {
    if (token == "Comma") {
        if (is_arg(get_token())) {
            if (is_argfollow(get_token())) {
                return true;
            }
        } else {
            // false for if is_arg is false
            error = true;
            // expects an argument a
            cout << "Parse Error: Assign expected." << endl;
            return false;
        }
    } 
    return false;

}

bool is_arg( string token ) {
    if (token == "String") {
        return true;
    }
    else if (is_expression(get_token())) {
        return true;
    }
    return false;
}

bool if_follow( string token ) {
    if (token == "Endif") {
        if (token == "Semicolon") {
            return true;
        }
    }
    else if (token == "Else") {
        if (is_block(get_token())) {
            if (get_token() == "Endif") {
                if (get_token() == "Semicolon") {
                    return true;
                }
            }
        }
    }
    return false;

}

bool is_expression( string token ) {
    if (is_trm(token)) {
        if (is_trmfollow(get_token())) {
            return true;
        }
    }
    return false;
}

// REVIST !!!
bool is_trmfollow( string token ) {
    if (token == "Plus") {
        if (is_expression(get_token())) {
            return true;
        }
    }
    else if (token == "Minus") {
        if (is_expression(get_token())) {
            return true;
        }
    }
    return false;
}

bool is_trm( string token ) {
    if (is_fac(token)) {
        if (is_facfollow(get_token())) {
            return true;
        }
    }
    return false;
}

bool is_facfollow( string token ) {
    if (token == "Multiply") {
        if (is_trm(get_token())) {
            return true;
        }
    }
    else (token == "Divide") {
        if (is_trm(get_token())) {
            return true;
        }
    } 
    return false;
}

bool is_fac( string token ) {
    if (is_lit(token)) {
        if (is_litfollow(get_token())) {
            return true;
        }
    }
    return false;
}


bool is_litfollow( string token ) {
    if (token == "Raise") {
        if (is_fac(token)) {

        }
    } 
    return false;

}

bool is_lit( string token) {
    if (token == "Minus") {
        if (is_val(get_token())) {
            return true;
        }
    }
    else if (is_val(token)) {
        return true;
    } 
    return false;
}

bool is_val( string token ) {
    if (token == "Identifier") {
        return identifier();
    }
    else if (token == "Number") {
        return true;
    }
    else if (token == "Sqrt") {
        val(get_token());
    }
    else {
        val(token);
    }
    return false;
}


bool is_condition ( string token ) {
    if (is_expression(token)) {
        if (is_rel(get_token())) {
            if (is_expression(token)) {
                return true;
            }
        }
    }
    return false;
}


bool is_rel ( string token ) {
    if ((token == "LessThan") || (token == "Equal") ||
        (token == "GreaterThan") || (token == "GTEqual") ||
        (token == "NotEqual") || (token == "LTEqual")) 
    {
        return true;
    }
    return false;
}


bool identifier() {
    if (get_token() == "Assign") {
        if (is_expression(get_token())) {
            if (get_token() == "Semicolon") {
                // valid identifier
                cout << "Assignment Statement Recognized" << endl;
                return true;
            }
            else {
                cout << "Parse Error: Semicolon expected." << endl;
                error = true;
                return false;
            }
        }
    } 
    else {
        cout << "Parse Error: Assign expected." << endl;
        error = true;
        return false;
    }
    return false;

}

bool print() {
    if (get_token() == "LeftParen") {
        if (is_arg(get_token())) {
            if (is_argfollow(get_token())) {
                if (get_token() == "RightParen") {
                    if (get_token() == "Semicolon") {
                        // valid print statement
                        cout << "Print Statement Recognized" << endl;
                        return true;
                    }
                    else {
                        cout << "Parse Error: Semicolon expected." << endl;
                        error = true;
                        return false;
                    }
                }
                else {
                    cout << "Parse Error: RightParen expected." << endl;
                    error = true;
                    return false;
                }
            }
        }
    }
    else {
        cout << "Parse Error: LeftParen expected." << endl;
        error = true;
        return false;
    }
    return false;
}

int if_statement() {
    if (is_condition(get_token())) {
        if (get_token() == "Colon") {
            if (is_block(get_token())) {
                if (if_follow(get_token())) {
                    cout << "If Statement Recognized." << endl;
                    return true;
                }
            }
        }
    }

    return false;
}


bool val( string token) {
    if (token == "LeftParen") {
        if (is_expression(get_token())) {
            if (get_token() == "RightParen") {
                return true;
            }
        }
    }

    return false;
}








// insert getting input

int main() {
    program(tokens[0]);
    // path currentPath = current_path();

    // // Go through each file in directory
    // // https://en.cppreference.com/w/cpp/filesystem/directory_iterator.html
    // for ( const auto& entry : directory_iterator(currentPath) ) {

    //     // Check if the file is a text file and not something else
    //     if ( entry.path().extension() == ".txt" ) {
    //         string filename = entry.path().filename().string();

    //         cout << filename << endl;
    //         // Check if the file has "input" in it
    //         // https://www.tutorialspoint.com/cpp_standard_library/cpp_regex_match.htm
    //         if ( regex_match( filename, regex(".*\\output_scan.*\\.txt") ) ) {

    //             // READ THE INPUT FILE
    //             // https://cplusplus.com/reference/fstream/ifstream
    //             ifstream the_file(entry.path());
    //             if ( !the_file.is_open() ) {
    //                 cout << "could not open the file " << filename << endl;
    //                 return 1;
    //             }

    //             // Replace "input" with "output_parse"
    //             // https://www.geeksforgeeks.org/cpp/regex_replace-in-cpp-replace-the-match-of-a-string-using-regex_replace
    //             string new_file = regex_replace( filename, regex("scan"), "parse" );
    //             path out_path = currentPath / new_file;

    //             // OPEN AN OUTPUT FILE
    //             // https://cplusplus.com/reference/fstream/ofstream
    //             // guide i'm following for this
    //             // https://www.geeksforgeeks.org/cpp/file-system-library-in-cpp-17
    //             ofstream out_file(out_path);
    //             if ( !out_file.is_open() ) {
    //                 cout << "could not open the output file " << new_file << endl;
    //                 return 1;
    //             }

    //             // array that has all the tkens
    //             // iterate through the lines
    //             while ( getline(the_file, line) ) {

    //                 // iterate through each character to get token
    //                 for ( int i=0; i<line.length(); i++ ) {
    //                     char c = line[i];
    //                     // stop at the white space
    //                     if ( isspace(c) ) {
    //                         break;
    //                     }
    //                     token += c;
    //                 }

    //                 tokens[lineNumber] = token;
    //                 lineNumber++;

    //             }

    //             // Start parsing
    //             program( tokens[0] );

                

    //             // End of File Token
    //             out_file << "EndofFile";
    //             cout << "Finished scanning " << filename << endl;

    //             the_file.close();
    //             out_file.close();

    //         }
    //     }
    // }

    return 0;
}


