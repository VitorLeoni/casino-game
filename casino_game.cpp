#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>

const int MIN_NUMBER = 1;
const int MAX_NUMBER = 10;
const int PAYOUT_MULTIPLIER = 9;
const long long STARTING_DEPOSIT_CENTS = 100 * 100;

std::string formatMoney(long long cents)
{
    std::ostringstream out;
    out << (cents < 0 ? "-" : "") << "$" << std::llabs(cents) / 100 << "."
        << std::setw(2) << std::setfill('0') << std::llabs(cents) % 100;
    return out.str();
}

std::string trim(const std::string &s)
{
    std::size_t start = 0, end = s.size();
    while (start < end && std::isspace(static_cast<unsigned char>(s[start])))
        start++;
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
        end--;
    return s.substr(start, end - start);
}

std::string readLine(const std::string &prompt)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
    {
        std::cout << "\nInput closed. Exiting.\n";
        std::exit(0);
    }
    return trim(line);
}

long long readMoneyCents(const std::string &prompt, long long minCents, long long maxCents)
{
    while (true)
    {
        std::string line = readLine(prompt);
        if (!line.empty() && line[0] == '$')
            line = trim(line.substr(1));

        errno = 0;
        char *end = nullptr;
        double value = std::strtod(line.c_str(), &end);
        bool parsed = !line.empty() && *end == '\0' && errno == 0 && std::isfinite(value);

        if (parsed)
        {
            long long cents = std::llround(value * 100.0);
            bool twoDecimals = std::fabs(value * 100.0 - static_cast<double>(cents)) < 1e-6;
            if (twoDecimals && cents >= minCents && cents <= maxCents)
                return cents;
        }
        std::cout << "  Invalid input. Please enter an amount between "
                  << formatMoney(minCents) << " and " << formatMoney(maxCents)
                  << " (at most 2 decimal places).\n";
    }
}

int readInt(const std::string &prompt, int minValue, int maxValue)
{
    while (true)
    {
        std::string line = readLine(prompt);
        errno = 0;
        char *end = nullptr;
        long value = std::strtol(line.c_str(), &end, 10);
        if (!line.empty() && *end == '\0' && errno == 0 &&
            value >= minValue && value <= maxValue)
        {
            return static_cast<int>(value);
        }
        std::cout << "  Invalid input. Please enter a whole number from "
                  << minValue << " to " << maxValue << ".\n";
    }
}

bool askYesNo(const std::string &prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
            return false;
        line = trim(line);
        for (char &c : line)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (line == "y" || line == "yes")
            return true;
        if (line == "n" || line == "no")
            return false;
        std::cout << "  Please type 'y' or 'n'.\n";
    }
}

void printRules()
{
    std::cout << "\n========================================\n"
              << "      CASINO NUMBER GUESSING GAME\n"
              << "========================================\n"
              << "Rules:\n"
              << "  1. Pick a number between " << MIN_NUMBER << " and " << MAX_NUMBER << ".\n"
              << "  2. Place a bet (up to your current balance).\n"
              << "  3. Guess right -> win " << PAYOUT_MULTIPLIER << "x your bet.\n"
              << "  4. Guess wrong -> lose your bet.\n"
              << "  5. Game over when your balance hits $0.\n"
              << "========================================\n\n";
}

int main()
{
    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(MIN_NUMBER, MAX_NUMBER);

    printRules();

    std::string name = readLine("Enter your name: ");
    if (name.empty())
        name = "Player";

    std::cout << "Welcome, " << name << "!\n";

    bool restart = false;
    do
    {
        restart = false;
        long long balance = STARTING_DEPOSIT_CENTS;
        const long long startingBalance = balance;
        std::cout << "\nYour starting deposit is " << formatMoney(balance) << ".\n";

        int roundsPlayed = 0;
        int wins = 0;
        bool wentBroke = false;

        while (balance > 0)
        {
            std::cout << "\n----------------------------------------\n"
                      << name << ", your balance is " << formatMoney(balance) << "\n";

            long long bet = readMoneyCents("Place your bet: $", 1, balance);
            int guess = readInt(
                "Guess a number (" + std::to_string(MIN_NUMBER) + "-" +
                    std::to_string(MAX_NUMBER) + "): ",
                MIN_NUMBER, MAX_NUMBER);

            int winningNumber = dist(rng);
            roundsPlayed++;

            std::cout << "\nThe winning number is... " << winningNumber << "!\n";

            if (guess == winningNumber)
            {
                long long winnings = bet * PAYOUT_MULTIPLIER;
                balance += winnings;
                wins++;
                std::cout << "*** JACKPOT! You won " << formatMoney(winnings) << "! ***\n";
            }
            else
            {
                balance -= bet;
                std::cout << "Sorry, you lost " << formatMoney(bet) << ".\n";
            }

            std::cout << "Current balance: " << formatMoney(balance) << "\n";

            if (balance <= 0)
            {
                std::cout << "\nYou're out of money. Better luck next time!\n";
                wentBroke = true;
                break;
            }

            if (!askYesNo("\nPlay another round? (y/n): "))
            {
                break;
            }
        }

        long long netResult = balance - startingBalance;
        std::cout << "\n========================================\n"
                  << "             GAME SUMMARY\n"
                  << "========================================\n"
                  << "Player:          " << name << "\n"
                  << "Rounds played:   " << roundsPlayed << "\n"
                  << "Rounds won:      " << wins << "\n"
                  << "Starting money:  " << formatMoney(startingBalance) << "\n"
                  << "Final balance:   " << formatMoney(balance) << "\n"
                  << "Net result:      " << (netResult >= 0 ? "+" : "") << formatMoney(netResult) << "\n"
                  << "========================================\n";

        if (wentBroke)
        {
            restart = askYesNo("\nStart a new game with a fresh " +
                               formatMoney(STARTING_DEPOSIT_CENTS) +
                               "? (y = restart, n = close): ");
        }
    } while (restart);

    std::cout << "\nThanks for playing, " << name << "!\n";
    return 0;
}
