#include <iostream>
#include "actionMenu.h"
#include "gameCollection.h"

using namespace std;

void task1()
{
    GameCollection gc;

    Game game1("GTA VI", "Rockstar", 2026, 429.00, Platform::PS5);
    Game game2("GTA V", "Rockstar", 2013, 199.00, Platform::PC);
    Game game3("Goat Simulator", "Some Studio", 2014, 59.00, Platform::PC);
    Game game4("Super Mario", "Nintendo Switch", 2017, 89.00, Platform::Switch);
    Game game5("Wiedzmin 3", "CD Project", 2014, 279.00, Platform::PC);

    gc.AddGame(game1);
    gc.AddGame(game2);
    gc.AddGame(game3);
    gc.AddGame(game4);
    gc.AddGame(game5);

    int actionMenuTopMargin = 10;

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

    int actionIdx = ChooseAction("ACTIONS:", options, 11, actionMenuTopMargin);

    CallFunctionOnIdx(actionIdx, gc);

    /*
    gc.DisplayAllGames();

    gc.DisplayByPlatform(Platform::PC);

    cout << "Deleting GTA V...\n\n";

    gc.DeleteByTitle("GTA V");

    gc.DisplayAllGames();

    gc.SortByPriceAsc();

    gc.DisplayAllGames();
    */
}

void task2()
{

}

int main()
{
    task1();
}
