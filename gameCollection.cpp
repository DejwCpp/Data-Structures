#include "gameCollection.h"
#include "actionMenu.h"
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <limits>
#include <Windows.h>


void CallFunctionOnIdx(int idx, GameCollection &gc)
{
    SetCursorVisibility(true);

    Game game;

    switch (idx)
    {
    // Add game
    case 0:
        {
            std::cout << "title: ";
            std::getline(std::cin, game.title);

            std::cout << "distributor: ";
            std::getline(std::cin, game.distributor);

            std::cout << "release year: ";
            std::cin >> game.releaseYear;

            std::cout << "price [PLN]: ";
            std::cin >> game.pricePLN;

            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

            int numberOfGames = gc.collection.size();

            // 22 - platform menu top margin
            game.platform = ChoosePlatform(22 + numberOfGames);

            gc.AddGame(game);

            std::cout << "Added game: " << game.title << "\n";

            Sleep(2000);
            break;
        }
    // Delete by title
    case 1:
        {
            std::string title;

            std::cout << "enter title: ";
            std::getline(std::cin, title);

            if (gc.DeleteByTitle(title))
            {
                std::cout << "\nDeleted game: " << title;
            }

            Sleep(2000);
            break;
        }
    // Display specific game info
    case 2:
        {
            // 3 - top margin
            int index = ChooseGame(gc, 3);

            if (index >= 0 && index < gc.collection.size())
            {
                std::string spacing(13, '\n');

                std::cout << spacing;

                gc.DisplayGame(static_cast<int>(index));
            }

            system("pause");
            break;
        }
    // Display all games info
    case 3:
        {
            gc.DisplayAllGames();

            system("pause");
            break;
        }
    // Display all games sorting by price (asc)
    case 4:
        {
            gc.SortByPriceAsc();
            gc.DisplayAllGames();

            system("pause");
            break;
        }
    // Display by platform
    case 5:
        {
            int numberOfGames = gc.collection.size();

            Platform p = ChoosePlatform(18 + numberOfGames);

            gc.DisplayByPlatform(p);

            system("pause");
            break;
        }
    // Display the cheapest game info
    case 6:
        {
            const Game* cheapest = gc.FindCheapestGame();

            if (cheapest != nullptr)
            {
                cheapest->DisplayInfo();
            }
            else
            {
                std::cout << "Collection is empty!\n";
            }

            system("pause");
            break;
        }
    // Display the most expensive game info
    case 7:
        {
            const Game* mostExpensive = gc.FindMostExpensiveGame();

            if (mostExpensive != nullptr)
            {
                mostExpensive->DisplayInfo();
            }
            else
            {
                std::cout << "Collection is empty!\n";
            }

            system("pause");
            break;
        }
    // Show the total value [PLN]
    case 8:
        {
            SetCursorVisibility(false);

            std::cout << "Total price: " << gc.CalculateTotalValue() << " [PLN]\n\n";

            system("pause");
            break;
        }
    // Show the average price [PLN]
    case 9:
        {
            SetCursorVisibility(false);

            std::cout << "Avg price: " << gc.CalculateAveragePrice() << " [PLN]\n\n";

            system("pause");
            break;
        }
    // Show numer of games on specific platform
    case 10:
        {
            std::cout << "============================\n";
            std::cout << "    PLATFORM    |   GAMES    \n";
            std::cout << "============================\n";

            std::cout << std::left << std::setw(16) << "PC"
                << "| " << gc.CountGamesOnPlatform(Platform::PC) << '\n';

            std::cout << std::left << std::setw(16) << "PS4"
                << "| " << gc.CountGamesOnPlatform(Platform::PS4) << '\n';

            std::cout << std::left << std::setw(16) << "PS5"
                << "| " << gc.CountGamesOnPlatform(Platform::PS5) << '\n';

            std::cout << std::left << std::setw(16) << "Xbox"
                << "| " << gc.CountGamesOnPlatform(Platform::Xbox) << '\n';

            std::cout << std::left << std::setw(16) << "Switch"
                << "| " << gc.CountGamesOnPlatform(Platform::Switch) << '\n';

            std::cout << "============================\n\n";

            system("pause");
            break;
        }
    }
    
}


int ChooseGame(const GameCollection& gc, int topMargin)
{
    if (gc.collection.empty())
    {
        std::cout << "Game collection is empty!\n";
        return -1;
    }

    std::vector<std::string> options;
    std::vector<const char*> optionsPtr;

    for (const auto& game : gc.collection)
    {
        options.push_back(game.title);
    }

    for (const auto& option : options)
    {
        optionsPtr.push_back(option.c_str());
    }

    int choice = ChooseAction(
        "",
        optionsPtr.data(),
        static_cast<int>(optionsPtr.size()),
        topMargin);

    return choice;
}


Platform ChoosePlatform(int topMargin)
{
    const char* options[] =
    {
        "PC",
        "PS4",
        "PS5",
        "Xbox",
        "Switch"
    };

    int choice = ChooseAction("CHOOSE PLATFORM:", options, 5, topMargin);

    switch (choice)
    {
    case 0: return Platform::PC;
    case 1: return Platform::PS4;
    case 2: return Platform::PS5;
    case 3: return Platform::Xbox;
    case 4: return Platform::Switch;
    default: return Platform::Unknown;
    }
}


////////////////////
// GAME STRUCTURE //
////////////////////

Game::Game(std::string title,
    std::string distributor,
    unsigned int releaseYear,
    double pricePLN,
    Platform platform)
    : title(title),
    distributor(distributor),
    releaseYear(releaseYear),
    pricePLN(pricePLN),
    platform(platform) {
}


void Game::DisplayInfo() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "===== GAME INFO =====\n"
              << "Title: "        << title       << '\n'
              << "Distributor: "  << distributor << '\n'
              << "Release year: " << releaseYear << '\n'
              << "Price (PLN): "  << pricePLN    << '\n'
              << "Platform: "     << platform    << "\n"
              << "=====================\n\n";
}


std::ostream& operator<<(std::ostream& os, Platform p) {
    switch (p) {
    case Platform::PS4:     return os << "PS4";
    case Platform::PS5:     return os << "PS5";
    case Platform::Xbox:    return os << "Xbox";
    case Platform::Switch:  return os << "Switch";
    case Platform::PC:      return os << "PC";
    case Platform::Unknown: return os << "Unknown";
    default:                return os << "Unknown";
    }
}


///////////////////////////////
// GAME COLLECTION STRUCTURE //
///////////////////////////////

void GameCollection::AddGame(const Game& game)
{
    collection.push_back(game);
}


bool GameCollection::DeleteByTitle(const std::string& title)
{
    std::string titleToLower = title;

    for (char& c : titleToLower)
    {
        c = tolower(static_cast<unsigned char>(c));
    }

    for (size_t i = 0; i < collection.size(); i++)
    {
        std::string currentTitle = collection[i].title;

        for (char& c : currentTitle)
        {
            c = tolower(static_cast<unsigned char>(c));
        }

        if (currentTitle == titleToLower)
        {
            collection.erase(collection.begin() + i);
            return true;
        }
    }

    std::cout << "Game: " << title << " not found\n";
    return false;
}


void GameCollection::DisplayGame(int n) const
{
    if (n < 0 || n >= collection.size())
    {
        std::cout << "Invalid game index!\n";
        return;
    }

    collection[n].DisplayInfo();
}


void GameCollection::DisplayAllGames() const
{
    std::cout << "==============================" << '\n'
              << "# Displaying all games info: #" << '\n'
              << "==============================" << "\n\n";

    for (int i = 0; i < collection.size(); i++)
    {
        DisplayGame(i);
    }
}


const Game* GameCollection::SearchByTitle(const std::string& title) const
{
    for (int i = 0; i < collection.size(); i++)
    {
        if (collection[i].title == title)
        {
            return &collection[i];
        }
    }
    return nullptr;
}


void GameCollection::DisplayByPlatform(Platform p) const
{
    std::ostringstream oss;

    oss << "#  All " << p << " games  #";

    std::string middle = oss.str();
    std::string border(middle.length(), '=');

    std::cout << border << '\n'
              << middle << '\n'
              << border << "\n\n";

    bool found = false;

    for (const auto& game : collection)
    {
        if (game.platform == p)
        {
            game.DisplayInfo();
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "There aren't any " << p << " games\n\n";
    }
}


void GameCollection::SortByPriceAsc()
{
    std::sort(collection.begin(), collection.end(),
        [](const Game& a, const Game& b)
        {
            return a.pricePLN < b.pricePLN;
        });
}


double GameCollection::CalculateTotalValue() const
{
    std::cout << std::fixed << std::setprecision(2);

    double sum = 0.0;

    for (const auto& game : collection)
    {
        sum += game.pricePLN;
    }
    return sum;
}


double GameCollection::CalculateAveragePrice() const
{
    std::cout << std::fixed << std::setprecision(2);

    if (collection.empty())
        return 0.0;

    return CalculateTotalValue() / collection.size();
}


const Game* GameCollection::FindCheapestGame() const
{
    if (collection.empty())
        return nullptr;

    const Game* cheapestGame = &collection[0];

    for (const auto& game : collection)
    {
        if (game.pricePLN < cheapestGame->pricePLN)
        {
            cheapestGame = &game;
        }
    }
    return cheapestGame;
}


const Game* GameCollection::FindMostExpensiveGame() const
{
    if (collection.empty())
        return nullptr;

    const Game* mostExpensiveGame = &collection[0];

    for (const auto& game : collection)
    {
        if (game.pricePLN > mostExpensiveGame->pricePLN)
        {
            mostExpensiveGame = &game;
        }
    }
    return mostExpensiveGame;
}


unsigned int GameCollection::CountGamesOnPlatform(Platform p) const
{
    return std::count_if(
        collection.begin(),
        collection.end(),
        [p](const Game& game)
        {
            return game.platform == p;
        }
    );
}


void GameCollection::DisplayGameTitles(int& margin) const
{
    std::cout << "===============" << '\n'
              << "# YOUR GAMES: #" << '\n'
              << "===============" << "\n\n";

    for (const auto& game : collection)
    {
        std::cout << "* " << game.title << '\n';
        margin++;
    }
}