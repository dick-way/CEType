#include <sys/util.h>
#include <ti/getcsc.h>
#include <ti/screen.h>
#include <ti/real.h>
#include <stdlib.h>
#include <keypadc.h>
#include <fontlibc.h>
#include <time.h>
#include <fileioc.h>
#include <string.h>
#include <graphx.h>
#include <sys/timers.h>
#include <time.h>
#include <math.h>

#include "gfx/theme.h"
#include "node/node.h"
#include "wordlist/list.h"
#include "constants.h"

void drawScreen(Node* head);

const uint8_t theme[3][7] = {{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06}, {0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D}, {0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14}};

const char* themeName[3] = {"Serika", "VSCode", "Terminal"};

const char* keyCharacter[27] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z", " "};

static kb_lkey_t keyMap[27] = {

    kb_KeyMath,
    kb_KeyApps,
    kb_KeyPrgm,
    kb_KeyRecip,
    kb_KeySin,
    kb_KeyCos,
    kb_KeyTan,
    kb_KeyPower,
    kb_KeySquare,
    kb_KeyComma,
    kb_KeyLParen,
    kb_KeyRParen,
    kb_KeyDiv,
    kb_KeyLog,
    kb_Key7,
    kb_Key8,
    kb_Key9,
    kb_KeyMul,
    kb_KeyLn,
    kb_Key4,
    kb_Key5,
    kb_Key6,
    kb_KeySub,
    kb_KeySto,
    kb_Key1,
    kb_Key2,
    kb_Key0

};

static kb_lkey_t tabKeyMap[5] = {

    kb_Up,
    kb_Down,
    kb_Left,
    kb_Right,
    kb_Enter

};

int keyEdge[27];
int tabKeyEdge[5];

const char* tabSetting[2][4] = {{"15", "30", "60", "120"}, {"10", "25", "50", "100"}};

int tabSettingValue[2][4] = {{15, 30, 60, 120}, {10, 25, 50, 100}};

int tabSelection[4] = {0, 1, 1, 0};

uint8_t var;
const char* appvar = "CEType";

int cursor[2] = {1, 0};

int hideSelection = 0;
int startedTyping = 0;

float timer_seconds = 0;
float difference = 1.0f;

float elapsed;

int themeLabelVisible = 0;  // Bug fix

void generateWords(Node** head) {

/*  gfx_SetColor(theme[tabSelection[3]][0]);
    gfx_FillRectangle(LINE_INDENT, BODY_Y, GFX_LCD_WIDTH - (2 * LINE_INDENT), (3 * MONOSPACED_SIZE) + ( 2 * LINE_SPACING));  */

    while (!appendNode(head, newNode(randomWord())));  /*  TODO: Only call number of times for word count  */

/*  for (int i = 0; i < 15; i++) {

        appendNode(head, newNode(randomWord()));

    }  */

}

void drawModeElement(int element) {

    gfx_SetTextBGColor(theme[tabSelection[3]][5]);

    uint8_t color = theme[tabSelection[3]][2];
    
    if (element == tabSelection[0]) {

        color = theme[tabSelection[3]][1];

    }

    if (cursor[0] == 1 && element == cursor[1] && startedTyping == 0) {

        if (hideSelection != 0) {

            color = theme[tabSelection[3]][3];

        } else {

            hideSelection = 1;

        }

    }

    gfx_SetTextFGColor(color);

    gfx_SetColor(color);

    if (element == 0) {
    
        gfx_FillCircle(41, TAB_Y + 12, 5);

        gfx_SetColor(theme[tabSelection[3]][5]);

        gfx_Line(41, TAB_Y + 8, 41, TAB_Y + 12);
        gfx_Line(41, TAB_Y + 13, 44, TAB_Y + 14);

        gfx_PrintStringXY("timed", 54, TAB_Y + 8);

    } else if (element == 1) {
    
        gfx_FillTriangle(106, TAB_Y + 17, 111, TAB_Y + 7, 116, TAB_Y + 17);

        gfx_SetColor(theme[tabSelection[3]][5]);

        gfx_FillTriangle(108, TAB_Y + 17, 111, TAB_Y + 11, 114, TAB_Y + 17);

        gfx_SetColor(color);

        gfx_FillRectangle(108, TAB_Y + 14, 6, 2);

        gfx_PrintStringXY("words", 124, TAB_Y + 8);

    } else if (element == 2 && themeLabelVisible == 1) {
        
        gfx_FillCircle(41, GFX_LCD_HEIGHT - 18, 5);

        gfx_SetColor(theme[tabSelection[3]][0]);

        gfx_FillCircle(41, GFX_LCD_HEIGHT - 18, 3);

        gfx_SetTextBGColor(theme[tabSelection[3]][0]);

        gfx_PrintStringXY("theme", 54, GFX_LCD_HEIGHT - 22);

        themeLabelVisible = 0;

    }

}

void drawValueElement(int element) {

    gfx_SetTextBGColor(theme[tabSelection[3]][5]);
    gfx_SetTextFGColor(theme[tabSelection[3]][2]);
    
    if ((tabSelection[0] == 0 && element == tabSelection[1]) || (tabSelection[0] == 1 && element == tabSelection[2])) {

        gfx_SetTextFGColor(theme[tabSelection[3]][1]);

        gfx_SetColor(theme[tabSelection[3]][1]);

    }

    if (cursor[0] == 2 && element == cursor[1] && startedTyping == 0) {

        gfx_SetTextFGColor(theme[tabSelection[3]][3]);

        gfx_SetColor(theme[tabSelection[3]][3]);

    }

    int offset = 0;

    for (int i = 0; i < element; i++) {

        offset += 8 * (strlen(tabSetting[tabSelection[0]][i]) + 1);

    }

    gfx_PrintStringXY(tabSetting[tabSelection[0]][element], 188 + offset, TAB_Y + 8);

}

void drawThemeElement(int element) {

    gfx_SetTextBGColor(theme[tabSelection[3]][0]);
    gfx_SetTextFGColor(theme[tabSelection[3]][2]);

    if (cursor[1] == element) {

        gfx_SetTextFGColor(theme[tabSelection[3]][3]);

    }

    gfx_PrintStringXY(themeName[(tabSelection[3] + element) % 3], 54, GFX_LCD_HEIGHT - (22 + (16 * element)));

}

int intCount(int integer) {

    if (integer < 10) return 1;
    if (integer < 100) return 2;
    if (integer < 1000) return 3;

    return 0;

}

void drawNumber(float elapsed) {

    gfx_SetMonospaceFont(8);

    gfx_SetTextBGColor(theme[tabSelection[3]][0]);
    gfx_SetTextFGColor(theme[tabSelection[3]][1]);

    if (elapsed == -1.0f) {

        gfx_SetColor(theme[tabSelection[3]][0]);
        gfx_FillRectangle(16, 86, 32, 8);

        int n = (tabSelection[0] == 0) ? 1 : 2;

        gfx_PrintStringXY(tabSetting[n - 1][tabSelection[n]], 16, 86);

    } else if (tabSelection[0] == 0) {

    /*  Timer  */

        int secs = (int) ceilf(elapsed <= 0.001f ? 0.0f : elapsed);
        char str[16];
        snprintf(str, sizeof(str), "%d", secs);

        gfx_SetColor(theme[tabSelection[3]][0]);
        gfx_FillRectangle(16 + (8 * intCount(secs)), 86, 16, 8);

        gfx_PrintStringXY(str, 16, 86);

    } else if (tabSelection[0] == 1) {

    /*  Word count  */

        char str[16];
        snprintf(str, sizeof(str), "%d/%d", (int) elapsed, tabSettingValue[1][tabSelection[2]]);

        gfx_PrintStringXY(str, 16, 86);

    /*  gfx_SetColor(theme[tabSelection[3]][0]);
        gfx_FillRectangle(16 + (8 * intCount((int) elapsed)), 86, 16, 8);  */

    }

    gfx_SetMonospaceFont(0);

}

int tabNavigation(Node* head, int keyPressed) {

    drawModeElement(cursor[1]);

    if (keyPressed == 0) {

        if (cursor[0] == 1 && cursor[1] == 2) {

            cursor[1] = tabSelection[0];

            themeLabelVisible = 1;

            drawModeElement(cursor[1]);
            drawModeElement(2);

        } else if (cursor[0] == 3) {

            int previous = cursor[1];
            
            cursor[1] = (cursor[1] + 1) % 3;

            drawThemeElement(previous);
            drawThemeElement(cursor[1]);

        }

    } else if (keyPressed == 1) {

        if (cursor[0] == 1 && cursor[1] != 2) {

            int previous = cursor[1];

            cursor[1] = 2;

            themeLabelVisible = 1;

            drawModeElement(previous);            
            drawModeElement(2);

        } else if (cursor[0] == 3) {

            int previous = cursor[1];

            cursor[1] = (cursor[1] + 2) % 3;

            drawThemeElement(previous);
            drawThemeElement(cursor[1]);
            
        }

    } else if (keyPressed == 2) {

        if (cursor[0] == 1 && cursor[1] == 1) {

            cursor[1] = 0;

            drawModeElement(0);
            drawModeElement(1);

        } else if (cursor[0] == 2) {

            if (cursor[1] != 0) {

                cursor[1]--;

                drawValueElement(cursor[1] + 1);
                drawValueElement(cursor[1]);

            } else if (cursor[1] == 0) {

                cursor[0] = 1;
                cursor[1] = 1;

                drawModeElement(1);
                drawValueElement(0);

            }

        }

    } else if (keyPressed == 3) {

        if (cursor[0] == 1) {

            if (cursor[1] == 0) {

                cursor[1] = 1;

                drawModeElement(0);
                drawModeElement(1);

            } else if (cursor[1] == 1) {

                cursor[0] = 2;
                cursor[1] = 0;

                drawModeElement(1);
                drawValueElement(0);
                
            }

        } else if (cursor[0] == 2 && cursor[1] != 3) {

            cursor[1]++;

            drawValueElement(cursor[1] - 1);
            drawValueElement(cursor[1]);

        }

    } else if (keyPressed == 4) {

        if (cursor[0] == 1 && cursor[1] != 2) {

            int previous = tabSelection[0];

            tabSelection[0] = cursor[1];

            drawModeElement(previous);
            drawModeElement(tabSelection[0]);

            for (int i = 0; i < 4; i++) {

                drawValueElement(i);

            }

            drawNumber(-1);

        /*  freeAllNodes(&head);
            generateWords(&head);
            printNodes(head, theme[tabSelection[3]]);  */  /*  TODO  */

        } else if (cursor[0] == 1 && cursor[1] == 2) {

            cursor[0] = 3;
            cursor[1] = 0;

            for (int i = 0; i < 3; i++) {

                drawThemeElement(i);

            }

        } else if (cursor[0] == 2) {

            int n = (tabSelection[0] == 0) ? 1 : 2;

            int previous = tabSelection[n];

            tabSelection[n] = cursor[1];

            drawValueElement(previous);
            drawValueElement(tabSelection[n]);

            drawNumber(-1);
        
        /*  freeAllNodes(&head);
            generateWords(&head);
            printNodes(head, theme[tabSelection[3]]);  */  /*  TODO  */

        } else if (cursor[0] == 3) {

            int skipOver = 0;

            if (cursor[1] == 0) {

                skipOver = 1;

            }

            tabSelection[3] = (tabSelection[3] + cursor[1]) % 3;

            cursor[0] = 1;
            cursor[1] = 2;

            gfx_SetColor(theme[tabSelection[3]][0]);

            gfx_FillRectangle(54, GFX_LCD_HEIGHT - 54, 64, 40);

            themeLabelVisible = 1;

            drawModeElement(2);

            if (skipOver == 0) {
                
                drawScreen(head);

            }

        }

    }

    return 0;

}

void textInput(Node* head) {

    clock_t start;

    do {

        kb_Scan();

        for (int i = 0; i < 27; i++) {

            if (kb_Data[keyMap[i] >> 8] & keyMap[i] && keyEdge[i] == 0 && cursor[0] != 3) {

                printChar(head, theme[tabSelection[3]], keyCharacter[i]);

                keyEdge[i] = 1;

                if (startedTyping == 0) {

                    startedTyping = 1;

                    if (tabSelection[0] == 0) {

                        timer_seconds = (float) tabSettingValue[0][tabSelection[1]];

                        start = clock();

                        difference = 0.0f;

                    }

                    if (cursor[0] == 1) {

                        themeLabelVisible = 1;

                        drawModeElement(cursor[1]);

                    } else if (cursor[0] == 2) {

                        drawValueElement(cursor[1]);

                    }

                }

            } else if (!(kb_Data[keyMap[i] >> 8] & keyMap[i])) {

                keyEdge[i] = 0;

            }

        }

        for (int i = 0; i < 4; i++) {

            if (kb_Data[7] & tabKeyMap[i] && tabKeyEdge[i] == 0 && startedTyping == 0) {

                tabNavigation(head, i);

                tabKeyEdge[i] = 1;

            } else if (!(kb_Data[7] & tabKeyMap[i])) {

                tabKeyEdge[i] = 0;

            }

        }

        if (kb_Data[6] & tabKeyMap[4] && tabKeyEdge[4] == 0 && startedTyping == 0) {

            tabNavigation(head, 4);

            tabKeyEdge[4] = 1;

        } else if (!(kb_Data[6] & tabKeyMap[4])) {

            tabKeyEdge[4] = 0;

        }

        if (kb_Data[6] & kb_Clear) {

            break;

        }

        if(getSelectionLine() == LINE_COUNT_MAX - 1) {

            gfx_sprite_t *buffer0 = gfx_MallocSprite(144, 8);
            if (!buffer0) return;

            gfx_sprite_t *buffer1 = gfx_MallocSprite(144, 8);
            if (!buffer1) { free(buffer0); return; }

            gfx_GetSprite(buffer0, 16, 118);
            gfx_GetSprite(buffer1, 160, 118);

            gfx_SetColor(theme[tabSelection[3]][0]);
            gfx_FillRectangle(16, 102, 288, 40);

            clearNodeLine(&head);

            printNodes(head, theme[tabSelection[3]]);

            gfx_Sprite(buffer0, 16, 102);
            gfx_Sprite(buffer1, 160, 102);

            free(buffer0);
            free(buffer1);

            gfx_SetColor(theme[tabSelection[3]][1]);

            gfx_FillRectangle(LINE_INDENT, BODY_Y + (MONOSPACED_SIZE + LINE_SPACING), 2, 8);

        }

        clock_t now = clock();
        elapsed = (float)(now - start) / CLOCKS_PER_SEC;
        
        if (startedTyping == 1 && tabSelection[0] == 0) {

            difference = timer_seconds - elapsed;

            drawNumber(difference);

        } else if (startedTyping == 1 && tabSelection[0] == 1) {

            drawNumber((float) getWordsTyped());

        }
    
    } while ((difference > 0 && tabSelection[0] == 0) || (getWordsTyped() <= tabSettingValue[1][tabSelection[2]] && tabSelection[0] == 1));  /*  TODO: Finish loop at word count  */

}

void drawTab() {

    gfx_SetColor(theme[tabSelection[3]][5]);

    gfx_FillRectangle((GFX_LCD_WIDTH - TAB_WIDTH) / 2, TAB_Y, TAB_WIDTH, TAB_HEIGHT);

    gfx_FillCircle((GFX_LCD_WIDTH - TAB_WIDTH) / 2, TAB_Y + BORDER_RADIUS, BORDER_RADIUS);
    gfx_FillCircle(((GFX_LCD_WIDTH - TAB_WIDTH) / 2) + TAB_WIDTH, TAB_Y + BORDER_RADIUS, BORDER_RADIUS);

    gfx_FillCircle((GFX_LCD_WIDTH - TAB_WIDTH) / 2, TAB_Y + TAB_HEIGHT - BORDER_RADIUS - 1, BORDER_RADIUS);
    gfx_FillCircle(((GFX_LCD_WIDTH - TAB_WIDTH) / 2) + TAB_WIDTH, TAB_Y + TAB_HEIGHT - BORDER_RADIUS - 1, BORDER_RADIUS);

    if (2 * BORDER_RADIUS < TAB_HEIGHT) {

        gfx_FillRectangle(((GFX_LCD_WIDTH - TAB_WIDTH) / 2) - BORDER_RADIUS, TAB_Y + BORDER_RADIUS, BORDER_RADIUS, TAB_HEIGHT - (2 * BORDER_RADIUS));
        gfx_FillRectangle(((GFX_LCD_WIDTH - TAB_WIDTH) / 2) + TAB_WIDTH + 1, TAB_Y + BORDER_RADIUS, BORDER_RADIUS, TAB_HEIGHT - (2 * BORDER_RADIUS));

    }

    themeLabelVisible = 1;

    for (int i = 0; i < 3; i++) {

        drawModeElement(i);

    }

    gfx_SetColor(theme[tabSelection[3]][0]);

    gfx_FillCircle(179, TAB_Y + 9, 3);
    gfx_FillCircle(179, TAB_Y + TAB_HEIGHT - 9, 3);

    gfx_FillRectangle(176, TAB_Y + 9, 7, 6);

    for (int i = 0; i < 4; i++) {

        drawValueElement(i);

    }

    gfx_SetTextBGColor(theme[tabSelection[3]][0]);
    gfx_SetTextFGColor(theme[tabSelection[3]][2]);

    gfx_SetColor(theme[tabSelection[3]][2]);

    gfx_SetColor(theme[tabSelection[3]][0]);

    gfx_PrintStringXY("v0.0", GFX_LCD_WIDTH - 94, GFX_LCD_HEIGHT - 22);

}

void drawScreen(Node* head) {

    gfx_SetTextTransparentColor(0xFF);

    gfx_FillScreen(theme[tabSelection[3]][0]);

    gfx_SetTextBGColor(theme[tabSelection[3]][0]);
    gfx_SetTextFGColor(theme[tabSelection[3]][3]);

    gfx_PrintStringXY("Type", 30, 14);

    gfx_SetTextBGColor(theme[tabSelection[3]][0]);
    gfx_SetTextFGColor(theme[tabSelection[3]][1]);

    gfx_PrintStringXY("CE", 14, 14);

    drawNumber(-1);

    gfx_SetTextBGColor(theme[tabSelection[3]][0]);
    gfx_SetTextFGColor(theme[tabSelection[3]][2]);

    drawTab();

    printNodes(head, theme[tabSelection[3]]);

}

int main(void) {

    srand(time(NULL));

    var = ti_Open(appvar, "r");

    if(var == 0) {

        var = ti_Open(appvar, "w");

        if (ti_Write(&tabSelection, sizeof(int), 4, var) != 4) {

            os_PutStrFull("Failed write");
            while (!os_GetCSC());
            return 1;

        }

    }

    var = ti_Open(appvar, "r");

    if (ti_Read(&tabSelection, sizeof(int), 4, var) != 4) {

        os_PutStrFull("Failed readback");
        while (!os_GetCSC());
        return 1;

    }

    cursor[1] = tabSelection[0];

    Node* head = NULL;

    gfx_Begin();

    generateWords(&head);

    for(int i = 0; i < LINE_COUNT_MAX; i++) {

        lineColMax(head, i);

    }

    for (int i = 0; i < SIZEOF_THEME_PALETTE; i++) {

        gfx_palette[i] = themePalette[i];

    }

    int n = (tabSelection[0] == 0) ? 1 : 2;

    timer_seconds = (float) tabSettingValue[n - 1][tabSelection[n]];

    drawScreen(head);

    textInput(head);  /*  TODO: Create new words list appropriate for word count. Update each time in a change for mode (timed/words) or setting value change  */

    gfx_End();  /*  TODO: Results screen (make it so its hard to accidently quit the app when typing and are suddenly stopped)  */

    if (tabSelection[0] == 0) {

        printf("WPM: %d\n", (int) ((getWordsTyped() + 1) / (tabSettingValue[0][tabSelection[1]] / 60.0f)));

    } else {

        printf("WPM: %d\n", (int) ((getWordsTyped() + 1) / (elapsed / 60.0f)));

    }

    do {

        kb_Scan();

    } while (kb_Data[6] != kb_Enter && kb_Data[6] != kb_Clear && kb_Data[1] != kb_Mode);


    var = ti_Open(appvar, "w");

    if (ti_Write(&tabSelection, sizeof(int), 4, var) != 4) {

        os_PutStrFull("Failed save");
        while (!os_GetCSC());
        return 1;

    }

    ti_Close(var);
    var = 0;

    return 0;

}