#include <iostream>
#include <string>
#include <random>
#include <thread>
#include <chrono>

std::string ANSI_COLOR_CODES[] = {
    "31", // red
    "32", // green
    "33", // yellow
    "35", // magenta
    "36", // cyan
};

std::string randomColor (std::string str) {
    int colorCodesCount = sizeof(ANSI_COLOR_CODES) / sizeof(std::string);
    int numUncolored = 4;

    // random generator
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> distr (0, colorCodesCount - 1 + numUncolored);
    int colorIndex = distr(gen);

    // white
    if (colorIndex > colorCodesCount) {
        return str;
    }

    // fun and dangerous
    return "\033[" + ANSI_COLOR_CODES[colorIndex] + "m" + str + "\033[0m";
}

std::string printTree(int size) {
    if (size < 1) return "";

    std::string tree;

    // create the layers of the three
    for (int i = 0; i < size; i++) {
        tree += std::string(size - i - 1, ' '); // spacing

        // draw the leaves
        for (int j = 0; j < i * 2 + 1; j++) {
            tree += randomColor("*");
        }
        tree += "\n";
    }

    // create the root of the tree
    if (size < 3) {
        // draw a small root
        tree += std::string(size - 1, ' ');
        tree += "|";
    } else {
        // draw a large root
        tree += std::string(size - 2, ' ');
        tree += "| |";
    }

    return tree;
}

[[noreturn]] int main() {
    while (true) {
        system("clear"); // clear the terminal screen
        std::cout << printTree(20) << std::endl;

        // delay
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
}