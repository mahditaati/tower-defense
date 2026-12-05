#include "topLevel.h"
#include <iostream>
#include <stdexcept>

using namespace std;

int main()
{
    try
    {
        topLevel game;
        game.game();
    }
    catch (const exception &error)
    {
        cerr << error.what() << endl;
        return 1;
    }
    return 0;
}
