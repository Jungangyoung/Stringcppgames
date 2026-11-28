// rogue.cpp : Diese Datei enthält die Funktion "main". Hier beginnt und endet die Ausführung des Programms.
// rogue.cpp: Diese Datei enthält die Funktion "main". Hier beginnt und endet die Ausführung des Programms.


#include <curses.h>
//#include "game.h"

struct Creature {
    int y;
    int x;
    char symbol;
};

//Declaration
void game_loop(void);

int main() {
    initscr(); // pdcurses takes over the console
    curs_set(0);//cursor invisible
    noecho();//do not show user input on screen
    keypad(stdscr, TRUE);// allow special keys

    //HelloWorld
    //mvprintw(LINES/2, COLS/2 - 8, "Hello Adventurer");
    //getch();

    game_loop();

    endwin();// return console to terminal
    return 0;
}

void game_loop(void) {
    Creature player {
        LINES / 2,
        COLS / 2,
        'µ'
    };
    mvaddch(player.y, player.x, player.symbol);

    int ch;
    while (ch = getch()) {
        bool game_over = false;
        clear();
        switch (ch) {
        case 'q':
            game_over = true;
            break;
        case KEY_UP:
            --player.y;
            break;
        case KEY_DOWN:
            ++player.y;
            break;
        case KEY_LEFT:
            --player.x;
            break;
        case KEY_RIGHT:
            ++player.x;
            break;
        }
        mvaddch(player.y, player.x, player.symbol);
        refresh();
        if (game_over)
            break;

    }

}
