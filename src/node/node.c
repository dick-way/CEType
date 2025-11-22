#include <stdio.h>
#include <stdlib.h>
#include <graphx.h>
#include <string.h>

#include "node.h"
#include "wordlist/list.h"
#include "constants.h"

int selectionLine = 0;
int selectionCol = 0;

int lcMax[] = {0, 0, 0};

int nonMonoShift = 0;
int cursorShift = 0;

int wordsTyped = 0;

Node* newNode(char* word) {

    Node* node = (Node*) malloc(sizeof(Node));

    if (node == NULL) return NULL;

/*  node->word = word;
    node->wordLength = strlen(word);  */
    
    size_t len = strlen(word);
    node->word = (char*) malloc(len + 1);
    if (!node->word) { free(node); return NULL; }
    memcpy(node->word, word, len + 1);
    node->wordLength = (int)len;

    node->next = NULL;

    return node;

/*  if (!word) return NULL;
    Node* node = malloc(sizeof(Node));
    if (!node) return NULL;
    size_t len = strlen(word);
    node->word = malloc(len + 1);
    if (!node->word) { free(node); return NULL; }
    memcpy(node->word, word, len + 1);
    node->wordLength = (int)len;
    node->line = -1;
    node->col = -1;
    node->next = NULL;
    return node;  */

}

uint8_t appendNode(Node** head, Node* newNode) {

    if (*head == NULL) {

        newNode->line = 0;
        newNode->col = 0;

        *head = newNode;

        return 0;

    } else {

        Node* current = *head;

        while (current->next != NULL) {

            current = current->next;

        }

        newNode->line = newWordLine(current->line, current->col, current->wordLength, newNode->wordLength);
        newNode->col = newWordCol(current->col, current->wordLength, newNode->wordLength);

        if (newNode->line == -1) {

            free(newNode->word);
            free(newNode);
            return 1;

        }

        current->next = newNode;

        return 0;

    }

    return 1;

/*  if (!newNode) return 1;
    if (*head == NULL) {
        newNode->line = 0;
        newNode->col = 0;
        *head = newNode;
        return 0;
    }
    Node* cur = *head;
    int safety = 0;
    while (cur->next != NULL) {
        cur = cur->next;
        if (++safety > 10000) return 1; detect corrupted list
    }
    newNode->line = newWordLine(cur->line, cur->col, cur->wordLength, newNode->wordLength);
    newNode->col  = newWordCol(cur->col, cur->wordLength, newNode->wordLength);
    if (newNode->line == -1) {
        free(newNode->word);
        free(newNode);
        return 1;
    }
    cur->next = newNode;
    return 0;  */

}

int newWordLine(int currentLine, int currentCol, int currentLength, int wordLength) {

    if (currentCol + currentLength + wordLength + 1 < LINE_COL_MAX) {

        return currentLine;

    }

    return (currentLine + 1) < LINE_COUNT_MAX ? currentLine + 1 : -1;

}

int newWordCol(int currentCol, int currentLength, int wordLength) {

    if (currentCol + currentLength + wordLength + 1 < LINE_COL_MAX) {

        return currentCol + currentLength + 1;

    }

    return 0;

}

void clearNodeLine(Node** head) {

    if(*head == NULL) return;

    Node* current = *head;
    Node* prev = NULL;

    while (current != NULL) {

        current->line -= 1;

        if (current->line == -1) {

            Node* toFree = current;

            if (prev == NULL) {

                *head = current->next;
                current = *head;

            } else {

                prev->next = current->next;
                current = prev->next;

            }

            free(toFree->word);
            free(toFree);

            continue;
        }

        prev = current;
        current = current->next;

    }

    while (!appendNode(head, newNode(randomWord())));

    lineColMax(*head, 0);
    lineColMax(*head, 1);
    lineColMax(*head, 2);

    if (selectionLine > 0) selectionLine -= 1;

}

void printNodes(Node* head, const uint8_t palette[]) {

    gfx_SetTextBGColor(palette[0]);
    gfx_SetTextFGColor(palette[2]);

    Node* current = head;
    
    while (current != NULL) {

        gfx_PrintStringXY(current->word, LINE_INDENT + (MONOSPACED_SIZE * current->col), BODY_Y + ((MONOSPACED_SIZE + LINE_SPACING) * current->line));

        current = current->next;

    }

}

int printChar(Node* head, const uint8_t palette[], const char* letter) {

    Node* current = head;

    int col = 0;
    char expected[2];

    while (current != NULL) {

        if (current->line == selectionLine) {

            col += current->wordLength + 1;

            if (selectionCol < col) {

                expected[0] = current->word[current->wordLength - (col - selectionCol - 1)];
                expected[1] = '\0';

                break;

            }

        }

        current = current->next;

    }

    if (current != NULL) {

        int idx = selectionCol - current->col;

        if (idx == 0 && strcmp(letter, " ") != 0) {

            wordsTyped++;

        }

    }

    if (col - selectionCol - 1 == current->wordLength && !strcmp(letter, " ")) {

        return 1;

    }

    gfx_SetTextBGColor(palette[0]);
    gfx_SetTextFGColor(palette[3]);

    int partialLength = 0;

    for (int i = 0; i < selectionCol - current->col; i++) {

        partialLength += gfx_GetCharWidth(current->word[i]);

    }

    nonMonoShift = ((selectionCol - current->col) * 8) - partialLength;

    if (col - selectionCol - 1 == 0 && !strcmp(letter, " ")) {

    /*  Ending space  */

        gfx_SetTextFGColor(palette[0]);

        gfx_PrintStringXY("0", LINE_INDENT + (MONOSPACED_SIZE * selectionCol) - nonMonoShift, BODY_Y + ((MONOSPACED_SIZE + LINE_SPACING) * selectionLine));  //  Hides cursor left behind

    } else if (col - selectionCol - 1 == 0 && strcmp(letter, " ")) {

    /*  Space overwrite  */

        gfx_SetTextFGColor(palette[6]);

        gfx_PrintStringXY(letter, LINE_INDENT + (MONOSPACED_SIZE * selectionCol) - nonMonoShift, BODY_Y + ((MONOSPACED_SIZE + LINE_SPACING) * selectionLine));

    } else if (col - selectionCol - 1 > 0 && !strcmp(letter, " ")) {

    /*  Space jump  */

        gfx_SetTextFGColor(palette[2]);

        gfx_PrintStringXY(&expected[0], LINE_INDENT + (MONOSPACED_SIZE * selectionCol) - nonMonoShift, BODY_Y + ((MONOSPACED_SIZE + LINE_SPACING) * selectionLine));

        Node* allign = head;

        while (allign != NULL) {

            if ((selectionLine == allign->line && selectionCol < allign->col) || selectionLine < allign->line) {

                selectionLine = allign->line;
                selectionCol = allign->col - 1;

                break;

            }

            allign = allign->next;

        }

    } else {

        if (strcmp(&expected[0], letter)) {
        
        /*  Incorrect character  */

            gfx_SetTextFGColor(palette[4]);

        /*  TODO: Calculate accuracy  */
        
        }

        gfx_PrintStringXY(&expected[0], LINE_INDENT + (MONOSPACED_SIZE * selectionCol) - nonMonoShift, BODY_Y + ((MONOSPACED_SIZE + LINE_SPACING) * selectionLine));

        partialLength = 0;

        for (int i = 0; i < selectionCol - current->col + 1; i++) {

            partialLength += gfx_GetCharWidth(current->word[i]);

        }

        cursorShift = ((selectionCol - current->col + 1) * 8) - partialLength;

    }

    if (selectionCol < lcMax[selectionLine]) {

        selectionCol++;

    } else if (selectionLine < LINE_COUNT_MAX - 1) {

        selectionCol = 0;
        selectionLine++;

    }

    gfx_SetColor(palette[1]);

    gfx_FillRectangle(LINE_INDENT + (MONOSPACED_SIZE * selectionCol) - cursorShift, BODY_Y + ((MONOSPACED_SIZE + LINE_SPACING) * selectionLine), 2, 8);  //  Blinker cursor

    nonMonoShift = 0;
    cursorShift = 0;

    return 0;

}

void lineColMax(Node* head, int line) {

    Node* current = head;

    int count = 0;

    while (current != NULL) {

        if(current->line == line) {

            count += current->wordLength + 1;

        }

        current = current->next;

    }

    lcMax[line] = count - 1;

}

int getSelectionLine() {

    return selectionLine;

}

void freeAllNodes(Node** head) {

    Node* cur = *head;

    while (cur != NULL) {

        Node* next = cur->next;
        free(cur->word);
        free(cur);
        cur = next;

    }

    *head = NULL;
    
    selectionLine = 0;
    selectionCol = 0;

    lcMax[0] = lcMax[1] = lcMax[2] = 0;

/*  if (!head || !*head) return;
    Node* cur = *head;
    while (cur) {
        Node* next = cur->next;
        free(cur->word);
        free(cur);
        cur = next;
    }
    *head = NULL;
    selectionLine = selectionCol = 0;
    lcMax[0] = lcMax[1] = lcMax[2] = 0;  */

}

int getWordsTyped() {

    return wordsTyped > 0 ? wordsTyped - 1 : 0;

}