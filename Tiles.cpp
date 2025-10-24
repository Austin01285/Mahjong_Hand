#include "Tiles.h"
#include <iostream>
#include <string>
#include <unordered_map>
#include <map>
#include <random>
#include <vector>
using namespace std;

Tiles::Tiles() {
    all_tiles = {
        {"Character 1", "🀇", 0}, {"Character 2", "🀈", 1}, {"Character 3", "🀉", 2},
        {"Character 4", "🀊", 3}, {"Character 5", "🀋", 4}, {"Character 6", "🀌", 5},
        {"Character 7", "🀍", 6}, {"Character 8", "🀎", 7}, {"Character 9", "🀏", 8},
        {"Bamboo 1", "🀐", 9}, {"Bamboo 2", "🀑", 10}, {"Bamboo 3", "🀒", 11},
        {"Bamboo 4", "🀓", 12}, {"Bamboo 5", "🀔", 13}, {"Bamboo 6", "🀕", 14},
        {"Bamboo 7", "🀖", 15}, {"Bamboo 8", "🀗", 16}, {"Bamboo 9", "🀘", 17},
        {"Dot 1", "🀙", 18}, {"Dot 2", "🀚", 19}, {"Dot 3", "🀛", 20},
        {"Dot 4", "🀜", 21}, {"Dot 5", "🀝", 22}, {"Dot 6", "🀞", 23},
        {"Dot 7", "🀟", 24}, {"Dot 8", "🀠", 25}, {"Dot 9", "🀡", 26},
        {"East Wind", "🀀", 27}, {"South Wind", "🀁", 28},
        {"West Wind", "🀂", 29}, {"North Wind", "🀃", 30},
        {"Red Dragon", "🀄", 31}, {"Green Dragon", "🀅", 32},
        {"White Dragon", "🀆", 33}
    };
    tile_hand_count.resize(34, 0); //Initialize all tile counts to 0
    winning_hands = {}; //Due to tile hand being empty, closest winning hands are unknown
    cache = {}; //For Memoization of max_sets_and_pairs results
}

vector<vector<int>> Tiles::get_winning_hands() {
    return winning_hands;
}

int Tiles::get_tile_index(const std::string& tile) {
    for (const auto& t : all_tiles) {
        if (t.type == tile) {
            return t.index; // Return the index of the tile
        }
    }
    return -1; // Tile not found
}

bool Tiles::is_winning_hand() const {
    for (const auto& hand : winning_hands) {
        // Check if tile_hand matches any winning hand
        if (tile_hand_count == hand) {
            return true;
        }
    }

    return false;
}

int Tiles::calculate_shanten(std::vector<int>& counts) {
    auto result = max_sets_and_pairs(counts, 0);
    int sets = result.first;
    int pairs = result.second;
    int shanten = 8 - (2 * sets + pairs);
    return shanten;
}

void Tiles::update_winning_hands() {
    winning_hands.clear();
    std::vector<int> counts_14 = tile_hand_count;
    //Calculate the current shanten for the hand
    auto result = max_sets_and_pairs(counts_14, 0);
    int current_shanten = calculate_shanten(counts_14);
    //If shanten is -1 (4 sets and 1 pair), it's a winning hand
    if (current_shanten < 0 && tile_total == 14) {
        winning_hands.push_back(tile_hand_count);
        return;
    } else {
        //If shanten is > -1, look for possible improvements by going through each discard/add combination
        std::vector<int> counts = tile_hand_count;
        int best_shanten = current_shanten;
        int index_to_discard = -1;
        int index_to_add = -1;
        for (int i = 0; i < counts.size(); i++) {
            for (int j = 0; j < counts[i]; j++) {
                counts[i]--; //Simulate removing a tile
                for (int k = 0; k < 34; k++) { //Iterate through all tiles to add
                    if (counts[k] < 4) { //Check if we can add a tile
                        counts[k]++;
                        int new_shanten = calculate_shanten(counts);
                        if (new_shanten < best_shanten) { //Check if shanten improved
                            best_shanten = new_shanten;
                            index_to_discard = i; //Sets the index of the tile to discard
                            index_to_add = k; //Sets the index of the tile to add
                        }
                        counts[k]--; // Backtrack
                    }
                }
                counts[i]++; // Backtrack
            }
        }
        if (index_to_discard != -1) {
            std::vector<int> possible_hand = tile_hand_count;
            possible_hand[index_to_discard]--;
            possible_hand[index_to_add]++;
            winning_hands.push_back(possible_hand);
            cout << "Suggested discard: " << all_tiles[index_to_discard].type << endl;
            cout << "Suggested add: " << all_tiles[index_to_add].type << endl;
        }
    }
}

string Tiles::generate_hand_key(const std::vector<int>& counts) const {
    string key;
    for (int count : counts) {
        key += to_string(count) + ",";
    }
    return key;
}

pair<int, int> Tiles::max_sets_and_pairs(std::vector<int>& counts, int current_index) {
    std::string key = generate_hand_key(counts); // Generate a unique key for the current counts
    if (cache.count(key)) { // If a value in the cache exists for this key, return that value
        return cache[key];
    }
    if (current_index >= counts.size()) {
        return {0, 0}; // Base case: no more tiles to process
    }
    if (counts[current_index] == 0) {
        return max_sets_and_pairs(counts, current_index + 1); // Skip empty tiles
    }
    pair<int, int> best_result = {0, 0};
    best_result = max_sets_and_pairs(counts, current_index + 1);
    if (counts[current_index] >= 3) {
        counts[current_index] -= 3;
        auto result = max_sets_and_pairs(counts, current_index);
        result.first += 1; // Found a set of three
        if (result.first > best_result.first ||
            (result.first == best_result.first && result.second > best_result.second)) {
                best_result = result;
        }
        counts[current_index] += 3; // Backtrack
    }
    if (counts[current_index] > 0 && current_index <= 26 && current_index % 9 < 7 &&
        counts[current_index + 1] > 0 && counts[current_index + 2] > 0) {
        counts[current_index]--;
        counts[current_index + 1]--;
        counts[current_index + 2]--;
        auto result = max_sets_and_pairs(counts, current_index + 1);
        result.first += 1; // Found a sequence
        if (result.first > best_result.first ||
            (result.first == best_result.first && result.second > best_result.second)) {
            best_result = result;
        }
        counts[current_index]++;
        counts[current_index + 1]++;
        counts[current_index + 2]++; // Backtrack
    }
    if (counts[current_index] >= 2) {
        counts[current_index] -= 2;
        auto result = max_sets_and_pairs(counts, current_index);
        // Only count the pair if the rest of the hand didn't already supply one.
        if (result.second == 0) { 
            result.second = 1; // Force the count to 1 if one is found
        }
        if (result.first > best_result.first ||
            (result.first == best_result.first && result.second > best_result.second)) {
            best_result = result;
        }
        counts[current_index] += 2; // Backtrack
    }
    cache[key] = best_result;
    return best_result;
}

void Tiles::print_hand() const {
    for (int i = 0; i < tile_hand_count.size(); i++) {
        for (int j = 0; j < tile_hand_count[i]; j++) {
            cout << all_tiles[i].symbol << " ";
        }
    }
    cout << endl;
}

void Tiles::print_winning_hands() const {
    cout << "List of closest winning hands:" << endl;
    for (const auto& hand : winning_hands) {
        for (int i = 0; i < hand.size(); i++) {
            for (int j = 0; j < hand[i]; j++) {
                cout << all_tiles[i].symbol << " ";
            }
        }
        cout << endl;
    }
}

void Tiles::create_tile_hand(int choice) { // Creates a tile hand based on user input or random generation
    if (choice == 1) {
        while (tile_total < 14) {
            cout << "Please insert 13 tiles to add to hand:" << endl;
            string input;
            getline(cin, input);
            if (add_tile(input)) {
                cout << "Successfully added " << input << " into hand." << endl;
            } else {
                cout << "Invalid tile. Try the format 'Bamboo 1', 'Character 5', 'Dot 9', 'East Wind', 'Red Dragon', etc." << endl;
            }
            cout << "Current hand size: " << tile_total << endl;
        }
    } else if (choice == 2) {
        //Randomly generate a tile hand
        //Calls for random tiles using a random number generator
        random_device rd;
        mt19937 gen(rd());
        for (size_t i = 0; i < 14; i++) {
            uniform_int_distribution<> dis(0, all_tiles.size() - 1);
            auto iter = all_tiles.begin();
            advance(iter, dis(gen));
            add_tile(iter->type);
        }
    } else {
        cout << "Invalid choice. Please select 1 or 2." << endl;
    }
}

int Tiles::tile_count(const std::string& tile) { //Count occurrences of a tile in the tile hand
    int index = get_tile_index(tile);
    if (index != -1) {
        return tile_hand_count[index];
    }
    return -1; //Tile not found in hand
}

bool Tiles::add_tile(const std::string& tile) { //Adds the inputed tile to the tile hand
    if (tile_total >= 14) { //Checks if hand is full (Contains 14 tiles)
        cout << "Hand is full. Cannot add more tiles." << endl;
        return false; //Hand is full
    }
    if (tile_count(tile) >= 4) {
        cout << "Cannot add more than 4 of the same tile." << endl;
        return false; //Cannot have more than 4 of the same tile
    }
    if (tile_count(tile) > -1) {
        tile_hand_count[get_tile_index(tile)]++;
        tile_total++;
        return true; //Adds a 1 to the count of the specific tile in hand
    }
}

bool Tiles::remove_tile(const std::string& tile) { //Removes the inputed tile from the tile hands 
    if (tile_count(tile) > 0) {
        tile_hand_count[get_tile_index(tile)]--;
        tile_total--;
        return true; //Tile removed successfully
    } if (tile_count(tile) == 0) {
        cout << "There's no tile of " << tile << " in the current hand." << endl;
        return false; //No tile of that type in hand
    }
    cout << "Tile doesn't exist." << endl;
    return false; //Tile doesn't exist
}