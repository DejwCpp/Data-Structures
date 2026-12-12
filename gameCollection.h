#pragma once
#include <iostream>
#include <string>
#include <vector>


enum class Platform { PS4, PS5, Xbox, Switch, PC, Unknown };

std::ostream& operator<<(std::ostream& os, Platform p);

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
    double PriceSum() const;
    double PriceAvg() const;
    const Game* LeastExpensive() const;
    const Game* MostExpensive() const;
    unsigned int NumberOfGamesOnPlatform(Platform p) const;
};


void CallFunctionOnIdx(int idx, GameCollection gc);