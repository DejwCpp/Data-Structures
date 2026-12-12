#include "gameCollection.h"
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <limits>


void CallFunctionOnIdx(int idx, GameCollection gc)
{
    Game game;

    switch (idx)
    {
    case 0:
        std::cout << "title: ";
        std::cin >> game.title;

        std::cout << "distributor: ";
        std::cin >> game.distributor;

        std::cout << "release year: ";
        std::cin >> game.releaseYear;

        std::cout << "price [PLN]: ";
        std::cin >> game.pricePLN;

        //std::cout << "platform: ";
        ///////////////////////////////////////// wprowadzanie platformy zrobie potem

        gc.AddGame(game);

        std::cout << "\nAdded game: " << game.title << "\n";
        break;

    case 1:
        std::string title;

        std::cout << "enter title: ";
        std::cin >> title;

        // zrobic tu tolower

        //gc.DeleteByTitle()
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
    std::cout << "Game info:\n"
        << "Title: " << title << '\n'
        << "Distributor: " << distributor << '\n'
        << "Release year: " << releaseYear << '\n'
        << "Price (PLN): " << pricePLN << '\n'
        << "Platform: " << platform << "\n\n";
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
    const Game* found = SearchByTitle(title);

    if (found != nullptr)
    {
        size_t index = found - collection.data();
        collection.erase(collection.begin() + index);
        return true;
    }

    std::cout << "Game: " << title << " not found\n";
    return false;
}


void GameCollection::DisplayGame(int n) const
{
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
    // creating header:
    //
    // ===================
    // #  All (p) games  #
    // ===================

    std::ostringstream oss;

    oss << "#  All " << p << " games  #";

    std::string middle = oss.str();
    std::string border(middle.length(), '=');

    std::cout << border << '\n'
        << middle << '\n'
        << border << "\n\n";


    for (int i = 0; i < collection.size(); i++)
    {
        if (collection[i].platform == p)
        {
            DisplayGame(i);
        }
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


double GameCollection::PriceSum() const
{
    double sum = 0.0;

    for (const auto& game : collection)
    {
        sum += game.pricePLN;
    }
    return sum;
}


double GameCollection::PriceAvg() const
{
    return PriceSum() / collection.size();
}


const Game* GameCollection::LeastExpensive() const
{
    Game cheapestGame;
    double cheapestPrice = std::numeric_limits<double>::max();

    for (const auto& game : collection)
    {
        if (game.pricePLN < cheapestPrice)
        {
            cheapestGame = game;
            cheapestPrice = cheapestGame.pricePLN;
        }
    }
    return &cheapestGame;
}


const Game* GameCollection::MostExpensive() const
{
    Game mostExpensiveGame;
    double highestPrice = 0.0;

    for (const auto& game : collection)
    {
        if (game.pricePLN > highestPrice)
        {
            mostExpensiveGame = game;
            highestPrice = game.pricePLN;
        }
    }
    return &mostExpensiveGame;
}


unsigned int GameCollection::NumberOfGamesOnPlatform(Platform p) const
{
    int countGames = 0;

    for (const auto& game : collection)
    {
        if (game.platform == p)
        {
            countGames++;
        }
    }
    return countGames;
}