#pragma once
#include <iostream>
#include <string>
#include <vector>


enum class Platform { PS4, PS5, Xbox, Switch, PC, Unknown };

std::ostream& operator<<(std::ostream& os, Platform p);

Platform ChoosePlatform(int topMargin);

struct Game {

    // data members
    std::string title;
    std::string distributor;
    unsigned int releaseYear;
    double pricePLN;
    Platform platform;


    // member functions
    Game(std::string title = "none",
        std::string distributor = "none",
        unsigned int releaseYear = 9999,
        double pricePLN = 0.0,
        Platform platform = Platform::Unknown);

    void DisplayInfo() const;
};

struct GameCollection {
    // data members
    std::vector<Game> collection;

    // member functions
    void AddGame(const Game& game);
    bool DeleteByTitle(const std::string& title);
    void DisplayGame(int n) const;
    void DisplayAllGames() const;
    const Game* SearchByTitle(const std::string& title) const;
    void DisplayByPlatform(Platform p) const;
    void SortByPriceAsc();
    double CalculateTotalValue() const;
    double CalculateAveragePrice() const;
    const Game* FindCheapestGame() const;
    const Game* FindMostExpensiveGame() const;
    unsigned int CountGamesOnPlatform(Platform p) const;
    void DisplayGameTitles(int& margin) const;
};


int ChooseGame(const GameCollection& gc, int topMargin);

void CallFunctionOnIdx(int idx, GameCollection &gc);