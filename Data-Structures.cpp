#include <iostream>
#include "actionMenu.h"
#include "gameCollection.h"

using namespace std;

void task1()
{
    GameCollection gc;

    Game game1("GTA VI", "Rockstar", 2026, 429.99, Platform::PS5);
    Game game2("GTA V", "Rockstar", 2013, 199.99, Platform::PC);
    Game game3("Goat Simulator", "Some Studio", 2014, 59.99, Platform::PC);
    Game game4("Super Mario", "Nintendo Switch", 2017, 89.99, Platform::Switch);
    Game game5("The witcher 3", "CD Project", 2014, 229.99, Platform::PC);

    gc.AddGame(game1);
    gc.AddGame(game2);
    gc.AddGame(game3);
    gc.AddGame(game4);
    gc.AddGame(game5);

    const char* options[] =
    {
        "Add game",
        "Delete by title",
        "Display specific game info",
        "Display all games info",
        "Display all games sorting by price (asc)",
        "Display by platform",
        "Display the cheapest game info",
        "Display the most expensive game info",
        "Show the total value [PLN]",
        "Show the average price [PLN]",
        "Show numer of games on specific platform"
    };

    while (true)
    {
        system("cls");

        int actionMenuTopMargin = 5;

        gc.DisplayGameTitles(actionMenuTopMargin);

        int actionIdx = ChooseAction("ACTIONS:", options, 11, actionMenuTopMargin);

        CallFunctionOnIdx(actionIdx, gc);
    }
}

void task2()
{

}

int main()
{
    task1();
    //task2();
}

