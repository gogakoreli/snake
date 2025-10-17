#include "input.h"
#include <termios.h>
#include <unistd.h>
#include <bits/stdc++.h>
#include <string>
#include <stdio.h>

using namespace std;

struct termios t;

void input_enter_off()
{
    tcgetattr(STDIN_FILENO, &t);
    t.c_lflag &= ~ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
}

void input_enter_on()
{
    tcgetattr(STDIN_FILENO, &t);
    t.c_lflag |= ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
}

Input get_input()
{
    Input result;
    result.type = INPUT_DIRECTION;
    result.direction = East;

    char user_input = getchar();
    switch (user_input)
    {
    case 'a':
        result.type = INPUT_DIRECTION;
        result.direction = West;
        break;
    case 'w':
        result.type = INPUT_DIRECTION;
        result.direction = North;
        break;
    case 'd':
        result.type = INPUT_DIRECTION;
        result.direction = East;
        break;
    case 's':
        result.type = INPUT_DIRECTION;
        result.direction = South;
        break;
        // user pressed enter to toggle cheating
      case 'h':
        result.type = INPUT_COMMAND;
        result.cmd = TOGGLE_CHEATING;
        break;
    default:
        result.type = INPUT_DIRECTION;
        result.direction = Error;
        cout << "Incorrect button clicked(" << user_input << ")" << endl;
        break;
    }
    return result;
}

void input_init()
{
    
}