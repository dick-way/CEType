#ifndef NODE_H
#define NODE_H

typedef struct Node {

    char* word;
    int wordLength;
    int line;
    int col;

    struct Node* next;

} Node;

Node* newNode(char* word);

uint8_t appendNode(Node** head, Node* newNode);

int newWordLine(int currentLine, int currentCol, int currentLength, int wordLength);

int newWordCol(int currentCol, int currentLength, int wordLength);

void clearNodeLine(Node** head);

void printNodes(Node* head, const uint8_t palette[]);

int printChar(Node* head, const uint8_t palette[], const char* letter);

void lineColMax(Node* head, int line);

int getSelectionLine();

void freeAllNodes(Node** head);

int getWordsTyped();

void setWordLimit(int lim);

void resetWordsGenerated();

int finishedPrinting();

int finishedTyping();

int getAccuracy();

int getCorrect();

int getTotal();

#endif