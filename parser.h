//  159.341 Assignment 1 Semester 1 2023 "
//  Submitted by: Reggie Claassen, 06043941 

#ifndef PARSER_H
#define PARSER_H

#include <iostream>
#include <stdio.h>
#include <cstring> 
#include <stdio.h>
#include <vector>
#include "common.h"


using namespace std;



bool getNext();
bool accept(string expected);
bool expectEND();
bool isChar(char c);
bool isNum(char c);
bool parseID();
bool parseExpression();
bool parseValue();
bool parseSET();
bool parseConstant();
bool parseAppend();
bool parseLIST();
bool parsePRINT();
bool parsePRINTlen();
bool parsePRINTcount();
bool parsePRINTwords();
bool parse();
bool parseliteral();
bool parseReverse();
void printErrorPointer();




#endif