#include <stdio.h>
#include <stdlib.h>
#include <graphx.h>
#include <string.h>

#include "node.h"
#include "wordlist/list.h"
#include "constants.h"

int selectionLine = 0;
int selectionCol = 0;

int lcMax[LINE_COUNT_MAX] = {0, 0, 0};

int nonMonoShift = 0;
int cursorShift = 0;

int wordsTyped = 0;

int wordsGenerated = 0;
int wordLimit = -1;

int spaceJumped = 0;

int charactersCorrect = 0;
int charactersTotal = 0;

Node* tail = NULL;

Node* newNode(char* word) {

    if (!word) return NULL;

    size_t len = strlen(word);

    Node* node = malloc(sizeof(Node));

    if (node == NULL) return NULL;
    
    node->word = malloc(len + 1);

    if (!node->word) {

        free(node);
        return NULL;

    }

    memcpy(node->word, word, len + 1);
    node->wordLength = (int) len;

    node->line = 0;
    node->col = 0;
    node->next = NULL;

    return node;

}

uint8_t appendNode(Node** head, Node* newNode) {

    if (*head == NULL) {

        newNode->line = 0;
        newNode->col = 0;
        newNode->next = NULL;

        *head = newNode;
        tail = newNode;

        return 0;

    }

    if (wordLimit != -1 && wordsGenerated + 2 > wordLimit) {

        return 1;

    }
    
    int line = newWordLine(tail->line, tail->col, tail->wordLength, newNode->wordLength);
    int col = newWordCol(tail->col, tail->wordLength, newNode->wordLength);

    if (line == -1) {

        free(newNode->word);
        free(newNode);
        return 1;

    }

    wordsGenerated++;

    newNode->line = line;
    newNode->col = col;
    newNode->next = NULL;

    tail->next = newNode;
    tail = newNode;

    return 0;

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

            if (toFree == tail) {

                tail = prev;

            }

            free(toFree->word);
            free(toFree);

            continue;
        }

        prev = current;
        current = current->next;

    }

    if (*head == NULL) {

        tail = NULL;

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
            charactersTotal += current->wordLength;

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

        spaceJumped = 1;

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
        
        } else {

            charactersCorrect++;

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
    tail = NULL;
    
    selectionLine = 0;
    selectionCol = 0;

    lcMax[0] = lcMax[1] = lcMax[2] = 0;

}

int getWordsTyped() {

    return wordsTyped;

}

void setWordLimit(int lim) {

    wordLimit = lim;

}

void resetWordsGenerated() {

    wordsGenerated = 0;

}

int finishedPrinting() {

    return (wordLimit != -1 && wordsGenerated + 2 > wordLimit);

}

int finishedTyping() {

    if ((tail->col + tail->wordLength - 1 < selectionCol || (tail->col < selectionCol && spaceJumped)) && tail->line == selectionLine && finishedPrinting()) {

        return 1;  /*  Finished typing  */

    }

    spaceJumped = 0;

    return 0;

}

int getAccuracy() {

    return charactersTotal != 0 ? (int) (100.0 * charactersCorrect / charactersTotal) : -1;

}

int getCorrect() {

    return charactersCorrect;

}

int getTotal() {

    return charactersTotal;

}