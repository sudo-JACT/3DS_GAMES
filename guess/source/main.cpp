#include "core.hpp"


#define NMAX 3000


int main() {


    int number = genNumber(NMAX);
    int j = 0;

    PrintConsole top;

    gfxInitDefault();

    // gfxSetWide(true);

    consoleInit(GFX_TOP, &top);

    // consoleInit(GFX_BOTTOM, &bottom);


    consoleSelect(&top);


    std::cout << "The number is between 0 and " << NMAX << std::endl;

    // std::cout << rand() % 1000;

    static SwkbdState swkbd;
    static char mybuf[60];
    static SwkbdStatusData swkbdStatus;
    static SwkbdLearningData swkbdLearning;
    SwkbdButton button = SWKBD_BUTTON_NONE;
    bool flag = false;


    while (aptMainLoop()) {

        hidScanInput();


        if (hidKeysDown() & KEY_START) {

            break;

        } else if (hidKeysDown() & KEY_B) {

            flag = true;

            swkbdInit(&swkbd, SWKBD_TYPE_NUMPAD, 1, 4);
            // swkbdSetPasswordMode(&swkbd, SWKBD_PASSWORD_HIDE_DELAY);
            swkbdSetValidation(&swkbd, SWKBD_ANYTHING, 0, 0);
            swkbdSetFeatures(&swkbd, SWKBD_FIXED_WIDTH);
            // swkbdSetNumpadKeys(&swkbd, L'ツ', L'益');
            button = swkbdInputText(&swkbd, mybuf, sizeof(mybuf));
        }

        if (flag) {

            j = atoi(mybuf);

            if (j == number) {

                std::cout << "\e[32mCORRECT\e[0m" << std::endl;

                sleep(5);

                gfxExit();

                exit(0);

            } else if (j < number) {

                std::cout << "\e[35m" << j << "\e[0m"
                          << " \e[31mIs To Small\e[0m" << std::endl;

            } else {

                std::cout << "\e[35m" << j << "\e[0m"
                          << " \e[31mIs To Large\e[0m" << std::endl;
            }

            flag = false;
        }

        gfxFlushBuffers();
        gfxSwapBuffers();

        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}
