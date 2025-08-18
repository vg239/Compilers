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
char \'.\'
at [@]
string \"(.^([%d]|[%f]|[%s]|[%c]))\"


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

{alpha}({alpha}|{digit}|{underScore})* return 33;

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

{digit}+ return 60;
({digit}+)\.({digit}+) return 61;

"%d"|"%f"|"%u"|"%s" return 62;
"\"" return 63;
"(" return 64;
")" return 65;
"{" return 66;
"}" return 67;

({digit}+)\.({digit}+)\.({digit}|\.)* return 71;
({digit}|{at})+({alpha}|{digit}|{underScore}|{at})* return 72;

. {}

%%

struct node{
	char token[100];
    char kind[100];
    int counter ;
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
    printf("\n\t******** SYMBOL TABLE ********\t\t\n");
    struct node *myNode;
    int i,j, k=1;
    printf("\nSNo \t|\tToken \t\t|\tToken Type \t|\t Times Used\t\n");
    for (i = 0; i < MOD; i++){
        if (symbolTable[i].count == 0){
            continue;
        }
        myNode = symbolTable[i].head;
        while (myNode != NULL){
            printf("%d\t\t", k);
            k++;
            printf("%s\t\t\t", myNode->token);
            printf("%s\t\t", myNode->kind);
            printf("%d\t\n", myNode->counter);
            myNode = myNode->next;
        }
	}

    printf("\n\t******** CONSTANT TABLE ********\t\t\n");
    i=0,j=0, k=1;
    printf("\nSNo \t|\tToken \t\t|\tToken Type \t|\t Times Used\t\n");
    for (i = 0; i < MOD; i++){
        if (constTable[i].count == 0){
            continue;
        }
        myNode = constTable[i].head;
        while (myNode != NULL){
            printf("%d\t\t", k);
            k++;
            printf("%s\t\t\t", myNode->token);
            printf("%s\t\t", myNode->kind);
            printf("%d\t\n", myNode->counter);
            myNode = myNode->next;
        }
	}
   	return;
}

int main(){
    int scan, singleLineCommentLineNo=0, inMultiLineComment=0, multiLineCommentStartLineNo=0, doubleQuote=0, doubleQuoteLineNumber=0, includeLineNo=0, defineLineNo=0;
	yyin = fopen("test8.c","r");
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
			insertToHashTable(yytext, "KEYWORD",symbolTable);
		}
		if(scan==33 && inMultiLineComment==0){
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
			insertToHashTable(yytext, "OPERATOR",constTable);
		}
		if((scan==53||scan==54||scan==63||(scan>=64 && scan<=68)) && inMultiLineComment==0){
			if(scan==63){
				doubleQuote++;
				doubleQuoteLineNumber = lineno;
			}
			insertToHashTable(yytext, "SPECIAL SYMBOL",constTable);
		}
		if(scan==55 && inMultiLineComment==0){
            insertToHashTable(yytext, "KEYWORD",symbolTable);
            includeLineNo = lineno;
		}
        if(scan==56 && inMultiLineComment==0){
            insertToHashTable(yytext, "KEYWORD",symbolTable);
            defineLineNo = lineno;
		}
		if(scan==57 && inMultiLineComment==0){
			insertToHashTable(yytext, "IDENTIFIER",symbolTable);
		}
		if(scan==60 && inMultiLineComment==0){
			insertToHashTable(yytext, "INTEGER CONSTANT",constTable);
		}
		if(scan==61 && inMultiLineComment==0){
			insertToHashTable(yytext, "FLOATING POINT CONSTANT",constTable);
		}
		if(scan==62 && inMultiLineComment==0){
            insertToHashTable(yytext, "FORMAT SPECIFIER",constTable);
		}
		if(scan==71 && inMultiLineComment==0){
			printf("ERROR!! CONSTANT WITH MULTIPLE \".\" at line %d\n",lineno);
		}
		if(scan==72 && inMultiLineComment==0){
			printf("ERROR!! UNKNOWN TOKEN WITH \"@\" at Line %d\n",  lineno);
		}
		if(scan==73 && inMultiLineComment==0){
			insertToHashTable(yytext, "CHARACTER CONSTANT",constTable);
		}
		if(scan==74 && inMultiLineComment==0){
			insertToHashTable(yytext, "SIGNED CONSTANT",constTable);
		}
		if(scan==75 && inMultiLineComment==0){
            if(lineno == includeLineNo){
                insertToHashTable(yytext, "HEADER FILE",constTable);
            }
            else{
                insertToHashTable(yytext, "STRING CONSTANT",constTable);
            }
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
