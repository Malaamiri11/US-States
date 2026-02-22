
/* Author: Mohamed Alaamiri
 Creation Date: 11/14/25
 Last Modification Date: 11/21/25
 Purpose: database is created to store information about US states and allow users to search by state 
 abbreviation or year of statehood.
 This program teaches how databases work in c++ but also how the backend works where states are stored from a file 
 in real time to be accessed by the user.
 Modern applications are built this way
 

 */



#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include "state.h"


std::vector<State> readStatesFromFile(const std::string& filename);
void displayMenu();
void searchByAbbreviation(const std::vector<State>& states);
void searchByYear(const std::vector<State>& states);
void displayHeader();

int main() {
    std::vector<State> states = readStatesFromFile("usstates.txt");
    
    if (states.empty()) {
        std::cout << "Error: Could not read states data or file is empty." << std::endl;
        return 1;
    }
    
    int choice;
    do {
        displayMenu();
        std::cout << "Please enter your choice (1-3): ";
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                searchByAbbreviation(states);
                break;
            case 2:
                searchByYear(states);
                break;
            case 3:
                std::cout << "Exiting program. Goodbye!" << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 3);
    
    return 0;
}

std::vector<State> readStatesFromFile(const std::string& filename) {
    std::vector<State> states;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::cout << "Error: Could not open file " << filename << std::endl;
        return states;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string abrv, name, capital, popStr, yearStr, congressStr;

        if (!std::getline(ss, abrv, ',')) continue;
        if (!std::getline(ss, name, ',')) continue;
        if (!std::getline(ss, capital, ',')) continue;
        if (!std::getline(ss, popStr, ',')) continue;
        if (!std::getline(ss, yearStr, ',')) continue;
        if (!std::getline(ss, congressStr, ',')) continue;

        auto trim = [](std::string &s) {
            while (!s.empty() && isspace((unsigned char)s.front())) s.erase(s.begin());
            while (!s.empty() && isspace((unsigned char)s.back())) s.pop_back();
        };

        trim(abrv); trim(name); trim(capital); trim(popStr); trim(yearStr); trim(congressStr);

        try {
            int population = std::stoi(popStr);
            int year = std::stoi(yearStr);
            int congress = std::stoi(congressStr);
            states.emplace_back(abrv, name, capital, population, year, congress);
        } catch (...) {
            // skip malformed lines
            continue;
        }
    }
    
    file.close();
    return states;
}

void displayMenu() {
    std::cout << "     US States Database " << std::endl;
    std::cout << "1. Search by state abbreviation (e.g. MI)" << std::endl;
    std::cout << "2. Search by year of statehood (e.g. 1837)" << std::endl;
    std::cout << "3. Exit program" << std::endl;
}

void searchByAbbreviation(const std::vector<State>& states) {
    std::string abrv;
    std::cout << "Enter state abbreviation: ";
    std::cin >> abrv;
    
    bool found = false;
    displayHeader();
    for (const State& state : states) {
        if (state.getStateAbrv() == abrv) {
            state.display();
            found = true;
            break;
        }
    }
    
    if (!found) {
        std::cout << "No state exists with this information." << std::endl;
    }
}

void searchByYear(const std::vector<State>& states) {
    int year;
    std::cout << "Enter year of statehood: ";
    std::cin >> year;
    
    bool found = false;
    displayHeader();
    for (const State& state : states) {
        if (state.getYear() == year) {
            state.display();
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No state exists with this information." << std::endl;
    }
}

void displayHeader() {
    std::cout << std::left << std::setw(5) << "State" 
              << std::setw(15) << "Name" 
              << std::setw(15) << "Capital" 
              << std::setw(12) << "Population" 
              << std::setw(8) << "Year" 
              << std::setw(10) << "#Congress" << std::endl;
    std::cout << std::string(65, '-') << std::endl;
}