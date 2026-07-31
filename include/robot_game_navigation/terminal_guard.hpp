#include <termios.h>
#include <unistd.h>
#include <csignal>
#include <iostream>

struct TerminalGuard
{
    termios orig_termios;

    TerminalGuard()
    {
        tcgetattr(STDIN_FILENO, &orig_termios);
        termios raw = orig_termios;
        raw.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    ~TerminalGuard()
    {
        tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
    }
};