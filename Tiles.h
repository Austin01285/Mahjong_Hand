#ifndef TILES_H
#define TILES_H
#include <string>
#include <unordered_map>
#include <map>
#include <vector>

struct MahjongTile {
    std::string type; // e.g., "Character 1", "Dot 5", "East Wind"
    std::string symbol; // e.g., Symbol representation like "🀇" for Character 1
    int index; // Unique index for the tile type
};

class Tiles {
    private:
        std::vector<MahjongTile> all_tiles;
        std::vector<int> tile_hand_count; // Vector to hold counts of each tile in hand
        std::vector<std::vector<int>> winning_hands; // Keeps a list of closest winning hands
        int tile_total; //Total number of tiles in hand
        std::unordered_map<std::string, std::pair<int, int>> cache; 
        //bool concealed;
    public:
        Tiles();
        bool add_tile(const std::string& tile);
        int get_tile_index(const std::string& tile);
        void create_tile_hand(int choice);
        bool remove_tile(const std::string& tile);
        int tile_count(const std::string& tile);
        void print_hand() const;
        bool is_winning_hand() const;
        void update_winning_hands();
        std::vector<std::vector<int>> get_winning_hands();
        void print_winning_hands() const;
        int calculate_shanten(std::vector<int>& counts);
        std::pair<int, int> max_sets_and_pairs(std::vector<int>& counts, int current_index);
        std::string generate_hand_key(const std::vector<int>& counts) const;
        //void set_concealed(bool is_concealed);
        //bool is_concealed() const;
};

#endif