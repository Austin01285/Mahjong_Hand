#include "Tiles.h"
#include <iostream>
#include <string>
#include <unordered_map>
#include <map>
#include <random>
#include <vector>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    Tiles game;
    cout << "Welcome to the Mahjong Tile Hand Manager!" << endl;
    cout << "Would you like to (1) create your own tile hand or (2) randomly generate a tile hand? ";
    string choice;
    getline(cin, choice);
    int choice_int = stoi(choice);
    while (choice_int != 1 && choice_int != 2) {
        cout << "Invalid choice. Please select 1 or 2: ";
        getline(cin, choice);
        choice_int = stoi(choice);
    }
    game.create_tile_hand(choice_int);
    game.update_winning_hands();
    game.print_winning_hands();
    cout << "Your current tile hand is: ";
    game.print_hand();
    while (!game.is_winning_hand()) {
        cout << "Enter 0 if you would like to quit, or any other key to continue: ";
        string cont;
        getline(cin, cont);
        if (cont == "0") {
            break;
        }
        cout << "Enter the tile you would like to remove: ";
        string tile_to_remove;
        getline(cin, tile_to_remove);
        while (!game.remove_tile(tile_to_remove)) {
            cout << "Enter a valid tile to remove: ";
            getline(cin, tile_to_remove);
        }
        cout << "Successfully removed " << tile_to_remove << " from hand." << endl;
        cout << "Your current tile hand is: ";
        game.print_hand();
        if (game.is_winning_hand()) {
            break;
        }
        cout << "Enter the tile you would like to add: ";
        string tile_to_add;
        getline(cin, tile_to_add);
        while (!game.add_tile(tile_to_add)) {
            cout << "Enter a valid tile to add: ";
            getline(cin, tile_to_add);
        }
        cout << "Successfully added " << tile_to_add << " into hand." << endl;
        game.update_winning_hands();
        if (game.is_winning_hand()) {
            break;
        }
        game.print_winning_hands();
        cout << "Your current tile hand is: ";
        game.print_hand();
    }

    if (game.is_winning_hand()) {
        cout << "Congratulations! You have a winning hand!" << endl;
    } else {
        cout << "Thank you for using the Mahjong Tile Hand Manager. Goodbye!" << endl;
    }
    return 0;
}