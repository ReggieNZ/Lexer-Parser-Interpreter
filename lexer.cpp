//  159.341 Assignment 1 Semester 1 2023 "
//  Submitted by: Reggie Claassen, 06043941 

#include <iostream>
#include <stdio.h>
#include <string> 
#include <stdio.h>
#include <vector>
#include "common.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

using namespace std;




extern vector<string> tokenVector;                  //reference the tokenVector in interpreter




void splitInput(string input){                      //this function seperate a string into small strings (Tokens) and pushes them into a vector
    string buffer = "";                             //initialise empty string to make strings
                                  
    bool quotation = false;                         //initialise bool to keep track if for loop is in quotation marks
    for(char& ch : input) {                         //for each ch in string:
        
        if (ch == '"'){                             //if ch is quotation
            buffer = buffer + ch;                   //add ch to string
            quotation = !quotation;                 //flip the boolean 

        } else if (quotation && ch == '"'){         //if inside quotations and ch is a quotation mark
            buffer = buffer + ch;                   //add ch to string
            quotation = !quotation;                 //flip the boolean 
            tokenVector.push_back(buffer);          //add the string to the token vector (this will be an literal for the parser)
            buffer = "";                            //set string to empty
        }
        else if (!quotation && ch == ';'){          //if not in quotations and ch is a END char
            tokenVector.push_back(buffer);          //add buffer string to vector token
            tokenVector.push_back(";");             //add END token to vector token
            buffer = "";
        }
        else if (!quotation && buffer!="" && ch == ' '){     //if not in quotations and string is not empty and ch is a space
            tokenVector.push_back(buffer);                   //push string to vector. this a token
            buffer = "";
        } else {
            buffer = buffer + ch;                           //else add ch to buffer
        }
        
    }
    if (quotation){                     //If the string but havent closed quotation mark
        tokenVector.push_back(buffer);      //push the invalid input to parser. Parser will provide error message
    }
    
}

 
void lexer(string input){
    splitInput(input);
    
}
    
        
        
    

    
    
    

