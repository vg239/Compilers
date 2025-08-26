%{
    #include<stdio.h>
    #include<string.h>
    #include<stdlib.h>

    int lineno = 1;
%}

alpha [A-Za-z]
digit [0-9]
underScore [_]
space [ ]
tab [\t]
newline [\n]
char \'[^\']*\'
at [@]
string \"[^\"]*\"
hex_digit [0-9a-fA-F]
octal_digit [0-7]
hex_constant 0[xX]{hex_digit}+
octal_constant 0{octal_digit}+
preprocessor_directive ^#.*


%%
{space}* {}
{tab}* {}

{string} return 75;
{char} return 73;

{newline} {lineno++;}

auto return 1;
break return 2;
case return 3;
char return 4;
const return 5;
continue return 6;
default return 7;
do return 8;
double return 9;
else return 10;
enum return 11;
extern return 12;
float return 13;
for return 14;
goto return 15;
if return 16;
int return 17;
long return 18;
register return 19;
return return 20;
short return 21;
signed return 22;
sizeof return 23;
static return 24;
struct return 25;
switch return 26;
typedef return 27;
union return 28;
unsigned return 29;
void return 30;
volatile return 31;
while return 32;

({alpha}|{underScore})({alpha}|{digit}|{underScore})* return 33;

[+-][0-9]{digit}*(\.{digit}+)? return 74;

"//" return 34;
"/*" return 35;
"*/" return 36;

"<=" return 37;
">=" return 38;
"==" return 39;
"!=" return 40;
"||" return 41;
"&&" return 42;
"=" return 43;
"+" return 44;
"-" return 45;
"*" return 46;
"/" return 47;
"%" return 48;
"<" return 49;
">" return 50;
"++" return 51;
"--" return 52;

"," return 53;
";" return 54;
"#include" return 55;
"#define" return 56;
"main()" return 57;
{preprocessor_directive} return 78;

{hex_constant}      return 76;
{octal_constant}    return 77;
{digit}+ return 60;
({digit}+)\.({digit}+) return 61;

"%d"|"%f"|"%u"|"%s" return 62;
"\"" return 63;
"(" return 64;
")" return 65;
"{" return 66;
"}" return 67;
"[" return 68;
"]" return 69;

({digit}+)\.({digit}+)\.({digit}|\.)* return 71;
({digit}|{at})+({alpha}|{digit}|{underScore}|{at})* return 72;

. {}

%%

struct node{
	char token[100];
    char kind[100];
    int counter;
    int lineNumber;
    char value[100];
    char dimensions[50];
    char returnType[50];
    char parameters[200];
	struct node *next;
};

struct hash{
	struct node *head;
	int count;
};

struct hash symbolTable[1000],constTable[1000];
int MOD = 1000;

struct node *newNode(char *token, char *kind){
	struct node *newnode;
	newnode = (struct node *) malloc(sizeof(struct node));
	strcpy(newnode->token, token);
	strcpy(newnode->kind, kind);
    newnode->counter = 1;
    newnode->lineNumber = lineno;
    strcpy(newnode->value, token);
    strcpy(newnode->dimensions, "-");
    strcpy(newnode->returnType, "-");
    strcpy(newnode->parameters, "-");
	newnode->next = NULL;
	return newnode;
}

int hashToken(char *token){
	int num=0;
	int i;
	for(i=0;token[i]!='\0';i++)
	{
		num = num + (int)token[i];
        num = num%MOD;
	}
	return num;
}

void printTokenDetails(int tokenType, char* tokenValue, int lineNum) {
    char* tokenTypeName;
    switch(tokenType) {
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
        case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30:
        case 31: case 32: case 55: case 56:
            tokenTypeName = "KEYWORD"; break;
        case 33: case 57:
            tokenTypeName = "IDENTIFIER"; break;
        case 34: case 35: case 36:
            tokenTypeName = "COMMENT"; break;
        case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46:
        case 47: case 48: case 49: case 50: case 51: case 52:
            tokenTypeName = "OPERATOR"; break;
        case 53: case 54: case 63: case 64: case 65: case 66: case 67: case 68: case 69:
            tokenTypeName = "SPECIAL_SYMBOL"; break;
        case 60:
            tokenTypeName = "INTEGER_CONSTANT"; break;
        case 61:
            tokenTypeName = "FLOAT_CONSTANT"; break;
        case 62:
            tokenTypeName = "FORMAT_SPECIFIER"; break;
        case 73:
            tokenTypeName = "CHARACTER_CONSTANT"; break;
        case 74:
            tokenTypeName = "SIGNED_CONSTANT"; break;
        case 75:
            tokenTypeName = "STRING_CONSTANT"; break;
        case 76:
            tokenTypeName = "HEX_CONSTANT"; break;
        case 77:
            tokenTypeName = "OCTAL_CONSTANT"; break;
        case 78:
            printf("This is the preprocessor_directive");
            tokenTypeName = "PREPROCESSOR_DIRECTIVE"; break;
        default:
            tokenTypeName = "UNKNOWN"; break;
    }
    printf("Line %d: Token '%s' identified as %s\n", lineNum, tokenValue, tokenTypeName);
}
void insertToHashTable(char *token, char *kind,struct hash *hashTable){
	int flag=0;
	int num;
	num = hashToken(token);
	struct node *newnode = newNode(token, kind);
	if (hashTable[num].head==NULL){
		hashTable[num].head = newnode;
	    hashTable[num].count = 1;
	    return;
	}
	struct node *myNode;
    myNode = hashTable[num].head;
	while (myNode != NULL){
        if (strcmp(myNode->token, token)==0){
            flag = 1;
            myNode->counter++;
            break;
        }
        myNode = myNode->next;
    }
	if(!flag){
		newnode->next = (hashTable[num].head);
		hashTable[num].head = newnode;
		hashTable[num].count++;
	}
	return;
}

void display(){
    printf("\n\t******** SYMBOL TABLE ********\n");
    struct node *myNode;
    int i,j, k=1;
    printf("\n%-5s | %-20s | %-15s | %-10s | %-12s | %-12s | %-25s\n", 
           "SNo", "Name", "Type", "Dimensions", "Frequency", "Return Type", "Parameters Lists");
    printf("------|----------------------|-----------------|------------|--------------|--------------|---------------------------\n");
    
    for (i = 0; i < MOD; i++){
        if (symbolTable[i].count == 0){
            continue;
        }
        myNode = symbolTable[i].head;
        while (myNode != NULL){
            printf("%-5d | %-20s | %-15s | %-10s | %-12d | %-12s | %-25s\n", 
                   k++, myNode->token, myNode->kind, myNode->dimensions, 
                   myNode->counter, myNode->returnType, myNode->parameters);
            myNode = myNode->next;
        }
	}

    printf("\n\t******** CONSTANT TABLE ********\n");
    k=1;
    printf("\n%-5s | %-20s | %-12s | %-20s | %-15s\n", 
           "SNo", "Variable Name", "Line Number", "Value", "Type");
    printf("------|----------------------|--------------|----------------------|------------------\n");
    
    for (i = 0; i < MOD; i++){
        if (constTable[i].count == 0){
            continue;
        }
        myNode = constTable[i].head;
        while (myNode != NULL){
            printf("%-5d | %-20s | %-12d | %-20s | %-15s\n", 
                   k++, myNode->token, myNode->lineNumber, myNode->value, myNode->kind);
            myNode = myNode->next;
        }
	}
   	return;
}

int main(int argc, char *argv[]){
    if(argc != 2) {
        printf("Usage: %s <test_file>\n", argv[0]);
        return 1;
    }
    int scan, singleLineCommentLineNo=0, inMultiLineComment=0, multiLineCommentStartLineNo=0, doubleQuote=0, doubleQuoteLineNumber=0, includeLineNo=0, defineLineNo=0;
	yyin = fopen(argv[1],"r");
	while(scan = yylex()){

		if(lineno == singleLineCommentLineNo){
			continue;
		}
		if(lineno!=doubleQuoteLineNumber && doubleQuoteLineNumber!=0){
			if(doubleQuote%2!=0){
				printf("\n******** ERROR!! INCOMPLETE STRING at Line %d ********\n\n", doubleQuoteLineNumber);
            }
            doubleQuote=0;
		}
		if((scan>=1 && scan<=32) && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
			insertToHashTable(yytext, "KEYWORD",symbolTable);
		}
		if(scan==33 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
            if(lineno == defineLineNo){
                insertToHashTable(yytext, "DEFINED IDENTIFIER",symbolTable);
            }
            else{
			    insertToHashTable(yytext, "IDENTIFIER",symbolTable);
            }
        }
		if(scan==34){
			printf("Single Line Comment Removed at line %d\n", lineno);
			singleLineCommentLineNo = lineno;
		}
		if(scan==35 && inMultiLineComment==0){
			printf("Multiline Comment Starts at line %d\n", lineno);
			multiLineCommentStartLineNo = lineno;
			inMultiLineComment = 1;
		}
		if(scan==36 && inMultiLineComment==0){
			printf("ERROR!! UNMATCHED MULTILINE COMMENT ENDs at Line %d BEFORE START", lineno);
		}
		if(scan==36 && inMultiLineComment==1){
			inMultiLineComment = 0;
			printf("Multiline Comment Ends at line %d\n", lineno);
		}
		if((scan>=37 && scan<=52) && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
			insertToHashTable(yytext, "OPERATOR",constTable);
		}
		if((scan==53||scan==54||scan==63||(scan>=64 && scan<=69)) && inMultiLineComment==0){
			if(scan==63){
				doubleQuote++;
				doubleQuoteLineNumber = lineno;
			}
			printTokenDetails(scan, yytext, lineno);
			insertToHashTable(yytext, "SPECIAL SYMBOL",constTable);
		}
		if(scan==55 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
            insertToHashTable(yytext, "KEYWORD",symbolTable);
            includeLineNo = lineno;
		}
        if(scan==56 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
            insertToHashTable(yytext, "KEYWORD",symbolTable);
            defineLineNo = lineno;
		}
		if(scan==57 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
			insertToHashTable(yytext, "IDENTIFIER",symbolTable);
		}
		if(scan==60 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
			insertToHashTable(yytext, "INTEGER CONSTANT",constTable);
		}
		if(scan==61 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
			insertToHashTable(yytext, "FLOATING POINT CONSTANT",constTable);
		}
		if(scan==62 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
            insertToHashTable(yytext, "FORMAT SPECIFIER",constTable);
		}
		if(scan==71 && inMultiLineComment==0){
			printf("ERROR!! CONSTANT WITH MULTIPLE \".\" at line %d\n",lineno);
		}
		if(scan==72 && inMultiLineComment==0){
			printf("ERROR!! UNKNOWN TOKEN WITH \"@\" at Line %d\n",  lineno);
		}
		if(scan==73 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
			insertToHashTable(yytext, "CHARACTER CONSTANT",constTable);
		}
		if(scan==74 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
			insertToHashTable(yytext, "SIGNED CONSTANT",constTable);
		}
		if(scan==75 && inMultiLineComment==0){
			printTokenDetails(scan, yytext, lineno);
            if(lineno == includeLineNo){
                insertToHashTable(yytext, "HEADER FILE",constTable);
            }
            else{
                insertToHashTable(yytext, "STRING CONSTANT",constTable);
            }
		}
        if(scan == 76 && inMultiLineComment == 0){
            printf("This is a hexadecimal constant %s",yytext);
        }
        if(scan == 77 && inMultiLineComment == 0){
            printf("This is a octal constant %s", yytext);
        }
        if(scan==78 && inMultiLineComment==0){
            printf("This is the preprocessor_directive %s \n\n",yytext);
        }
	}
	if(inMultiLineComment==1){
		printf("ERROR!! UNMATCHED COMMENT STARTING at line %d\n",multiLineCommentStartLineNo);
    }
	display();
}

int yywrap(){
	return 1;
}
