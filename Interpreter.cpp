//  159.341 Assignment 1 Semester 1 2023 "
//  Submitted by: Reggie Claassen, 06043941 

#include <iostream>
#include <vector>  
#include <sstream>  
#include <map>
#include "parser.h"             //parser header files;
#include "lexer.h"              //header header files;
#include "common.h"             //header file to store vectors between parser,lexer and interpeter.
#include <string> 

using namespace std;
#define PARSER_H

//declare functions
void set(), append(), print(), list(), printwords(), printlength(), printwordcount(), reverse(), interpret(), printInformation();;
bool isVariable(string varName);  
string recursiveExpression(string sntnc);

//declare vector to hold token information and type
vector<string> tokenVector;
vector<string> typeVector;  


//declare data structure to hold variables

struct var{                     //stuct hold each string
    string sentence;
};
map<string, var> variablesMAP;  //map to hold each struct


string nexttoken, nextType;     
int i = 0;


void getNextToken(){            //function the iterate through the tokens in the vector
    
    nexttoken = tokenVector[i];
    nextType = typeVector[i];
    i++;
}


int main (int argc, char *argv[]){
    printInformation ();            //print assignment information
    while (true){                   //while user does not type exit;
        tokenVector.clear();        //clear the vectors
        typeVector.clear();
        i=0;
        string input;
        
        getline(cin, input);        //get input from user
        if (input == "exit;"){      
            break;
        }
        lexer(input);               //call lexer function to break input into vector string
        if(parse()){                //call parser to error check input
            interpret();            //if no errors call interpretter 
        }
    }  


}

void interpret(){                   //call function based on first token
    string temp ="";
    getNextToken();             
    if (nexttoken=="set"){set();}
    if (nexttoken=="append"){append();}
    if (nexttoken=="print"){print();}
    if (nexttoken=="list"){list();}
    if (nexttoken=="reverse"){reverse();}
    if (nexttoken=="printwords"){printwords();}
    if (nexttoken=="printlength"){printlength();}
    if (nexttoken=="printwordcount"){printwordcount();}
    if (nexttoken=="reverse"){reverse();}

}

string recursiveExpression(string sntnc){                   //this function recursively goes through an expression
    getNextToken();                                         //get token
    if (nextType=="end"){return sntnc;}                     //if token is END then return the current sentence
    if (nextType=="literal"){                               //if token is a literal:
        string temp = nexttoken;                                //initialise a temp sting
        temp.pop_back();                                        //remove end Quatation marks
        temp.erase(0, 1);                                       //remove start Quatation marks

        return recursiveExpression(sntnc + temp);               //return sentence + recursiveExpression output
    } 
    if (nextType=="id"){                                        //if the token is an ID token:
        if (isVariable(nexttoken)){                                 //check if the token is an previously initialised variable:
            string temp= (variablesMAP[nexttoken].sentence);            //get string value of the input    
            return recursiveExpression(sntnc + temp);                   //return string value + recursiveExpression output
        }
    } 
    if (nextType=="plus"){                                  //if token is a PLUS token then return next token in recursiveExpression output
        return recursiveExpression(sntnc);
    }
    if (nextType=="constant"){                              //if token is a constant then return corrcect constant with the  next token in recursiveExpression output
        if (nexttoken=="SPACE"){return recursiveExpression(sntnc + " ");}
        else if (nexttoken=="TAB"){return recursiveExpression(sntnc + "\t");}
        else if (nexttoken=="NEWLINE"){return recursiveExpression(sntnc + "\n");}
        else{return recursiveExpression(sntnc);} 
    }
    return "";
    
}

void set(){                                                   //function to create variables
    getNextToken();                                           //get the next token (this should be the variable name)
    string varName = nexttoken;                               
    variablesMAP[varName] = var();                            //make a new var stuct inside the variable map and call the key to the map the variable name
    variablesMAP[varName].sentence = recursiveExpression("");   //recursiveExpression call to get the sentence string for this variable
    
    

}

void append(){                                                  //function to append to the string element in a variable
    getNextToken();                                             //get the next token (this should be the variable name)
    string varName = nexttoken;                                 
    if (isVariable(varName)) {                                          //check if the variable has been set in the variable map
        variablesMAP[varName].sentence += recursiveExpression("");      //call recursiveExpression to get expression and add to variable
    }
}


void print(){                                                   //this function will print expression
   
    cout <<recursiveExpression("")<< endl;                          
 
}

void list(){                                                            //this function prints out all the keys in the variable map
    cout << "Identifier list (" << variablesMAP.size() << "):" << endl;
    for ( const auto &myPair : variablesMAP ) {
        string k =  myPair.first;
        var v =  myPair.second;
        cout << k << " : " << v.sentence << endl;
    }
}

void printwords(){                                                      //this function print individual words for the particular variable
    cout << "Words are:" << endl;
    string seperateWord,temp = recursiveExpression("");
    stringstream X(temp);
    while (getline(X, seperateWord, ' ')) {                             //seperate words by the space char
        if (seperateWord == "-"){                                       //if the word == '-': do not print it
        // do nothing
        } else if (seperateWord.back()==':' || seperateWord.back()==','  || seperateWord.back()=='.' || seperateWord.back()=='!'|| seperateWord.back()=='?'|| seperateWord.back()==';'){
            seperateWord.pop_back();                                    //if the word == ends with punctuation: remove the punctuation
            cout << seperateWord << endl;
        } else {
            cout << seperateWord << endl;
        }
    } 

}
void printlength(){                                                     //this function prints the char count of the resulted expression 
    cout << "Length is: " << recursiveExpression("").size()<< endl;
}

void printwordcount(){                                                  //this function prints the number of words of the resulted expression 
    string seperateWord,temp = recursiveExpression("");
    stringstream X(temp);
    int i =0;
    while (getline(X, seperateWord, ' ')) {
        if (seperateWord == "-"){                                       //if the word == '-': do not count it
            // do nothing
        } else {
            i++;
        }
        
    }
    cout << "Wordcount is: " << i << endl;
}
bool isVariable(string varName){                                        //this function checks if the variable ID the user entered has been set before trying to access it
    for ( const auto &myPair : variablesMAP ) {
        string k =  myPair.first;

        if (k==varName){return true;}
    }
       
    cout << "ID: \"" << varName << "\" not found" << endl;
    
    return false;

}

void reverse(){                                                         //this function reverses the words in a sentence

    getNextToken();                                                     //get next token
    string varName = nexttoken;                                         //next token is the variable id
    if (isVariable(varName)) {
        string reverseSentence ="";
        string s;
        string temp = variablesMAP[varName].sentence;
        stringstream X(temp);                                           //seperate words by the space char 
        while (getline(X, s, ' ')) {                                    //for each word add it together in reverse order
            if (s.back()==':' || s.back()==','  || s.back()=='.' || s.back()=='!'|| s.back()=='?'|| s.back()==';'){ //remove punctuation from characters
                s.pop_back();
            }
            reverseSentence =  s + " " + reverseSentence;
        }
        variablesMAP[varName].sentence = reverseSentence;               //change variable in variable maps string variable
    } else {
        cout << "ID: " << varName << " not found" << endl;
    }

    
}

void printInformation(){
    cout << "-----------------------------------------" << endl;
    cout << " 159.341 Assignment 1 Semester 1 2023    " << endl;
    cout << " Submitted by: Reggie Claassen, 06043941 "  << endl;
    cout << "-----------------------------------------" << endl;
}

